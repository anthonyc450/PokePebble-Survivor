// Focused cases, independent of the balance player. One CSV row per setup.
// IDs 0..899999, 90,000 per family. The PRNG for arranging a case is
// separate from the game's own RNG, so any ID can be replayed in isolation.
#include <stdio.h>
#include "../src/c/game.h"
static unsigned state;
static int n(int count){
 state=state*1664525u+1013904223u;
 return (state>>5)%count;
}
static int variant,observed,expected,errors;
static void expect(int actual,int want,int flag){
 if(actual!=want){
  if(!errors){observed=actual;expected=want;}
  errors|=flag;
 }
}
static int partner,region,hard,type;
static void boot(int mode){
 begin_run(partner,(Plan){mode,region,type,hard},21000+n(7300));
}
static void place(int i,int hp){
 int x,y;
 do{x=n(171)-85;y=n(151)-75;}while(blocked(x,y));
 g.m[i]=(Mob){x,y,hp};g.max_enemy[i]=hp;g.kind[i]=i?3:4;
 face_spawn(i);
}
static int base_type(int p){
 if(p<4)return p;
 const int t[]={1,0,2};return t[(p-4)%3];
}
static void damage_case(void){
 boot(QUICK);
 int p=n(25),id=n(7),rank=1+n(5),add=n(6),hp=1+n(70),i=1+n(23);
 variant=id;
 if(p==3)p=4;
 place(i,hp);
 g.level=1+n(60);g.rank[id]=rank;g.rank[POWER]=add;
 g.rival[i]=p+1;g.rival_stage[i]=n(3);
 const int base[]={4,5,3,2,3,2,6};
 int attack=id==4?2:id,def=base_type(p);
 int damage=base[id]+3*(rank-1)/2+(g.level>=5)+(g.level>=10)+add;
 if(hard>=2 && base_type(partner)==2 && id==2)damage++;
 if(attack<3 && def!=attack){
  if((attack+1)%3==def)damage=(damage*3+1)/2;
  else damage=(damage*3+2)/4;
 }
 strike(i,move_damage(id),id);
 expect(g.m[i].hp,hp>damage?hp-damage:0,1);
 expect(g.kills,hp<=damage,2);
 expect(g.landed,1,4);
 expect(g.impacts[0].kind,id,8);
 if(hp<=damage){strike(i,15,id);expect(g.kills,1,16);}
}
static void level_case(void){
 boot(n(MODES));variant=2+n(32);
 // Populate a valid hand by replaying the preceding drafts.
 while(g.level<variant-1){
  g.level++;draft();if(!g.offer_count)break;choose(n(g.offer_count));
 }
 int before=g.level,oldhp=g.maxhp,old=g.hp,carry=n(45);
 g.xp=xp_needed()+carry;collect();
 int milestone=before==4 || before==9;
 expect(g.level,before+1,1);expect(g.xp,carry,2);
 expect(g.maxhp,oldhp+milestone,4);expect(g.hp,old+milestone,8);
 expect(g.mode,BOOST,16);
 if(g.mode!=BOOST || !g.offer_count)return;
 for(int j=0;j<g.offer_count;j++){
  int id=g.offers[j];
  expect(id>=0 && id<CARDS && g.rank[id]<MAX_RANK,1,32);
  for(int k=0;k<j;k++)expect(g.offers[k]==id,0,64);
  if(world.mode==RIFT)expect(id==BOON_BASE+CHARM || id==BOON_BASE+CIRCLE_THROW,0,128);
 }
 int choice=n(g.offer_count),id=g.offers[choice],rank=g.rank[id];
 choose(choice);choose(choice);
 expect(g.rank[id],rank+1,256);expect(g.used<=SLOTS && g.mode==RUN,1,512);
}
static void special_case(void){
 boot(QUICK);
 g.level=1+n(35);
 int id=n(SPECIAL_COUNT),count=1+n(16),boss=n(2);
 variant=id;g.rank[BOON_BASE+id]=1+n(5);g.rank[POWER]=n(6);
 for(int i=0;i<count;i++)place(i+1-boss,1+n(80));
 if(boss)g.boss_hp=g.m[0].hp;
 bool target=false;
 int r=id==HEAT_WAVE?96:id==LEAF_STORM?60:270;
 for(int i=0;i<COUNT;i++)if(g.m[i].hp && (i || (id!=CHARM && id!=CIRCLE_THROW)) && distance_to(&g.m[i])<=r*r)target=true;
 int ok=fire_special(id);expect(ok,target,1);
 if(!ok){expect(g.special.cool,0,2);return;}
 expect(g.special.cool,120,4);expect(fire_special(id),0,8);
 for(int t=0;t<120;t++){
  special_tick();
  if(g.special.ttl)for(int i=0;i<COUNT;i++)if(g.m[i].hp)special_holds(i);
  if(t==39)expect(g.special.ttl,0,16);
  if(t==118)expect(fire_special(id),0,32);
 }
 expect(g.special.cool,0,64);
 expect(blocked(g.x,g.y) || !on_screen(g.x,g.y),0,128);
 expect(live_count()+g.kills,count,256);
 for(int i=0;i<COUNT;i++)if(g.m[i].hp)expect(blocked(g.m[i].x,g.m[i].y),0,512);
}
static void pursuit_case(void){
 boot(QUICK);
 world.col=n(81)-40;world.row=n(81)-40;map_load(world.map);
 int d=n(4),axis=n(9)-4;
 variant=d;
 int dx=d==0?1:d==1?-1:0,dy=d==2?1:d==3?-1:0;
 g.x=dx>0?99:dx<0?-100:axis;g.y=dy>0?89:dy<0?-90:axis;
 // The four central doorways are open. Start the pursuer on a walkable cell.
 int u;
 do{u=cell(5*(n(37)-18),5*(n(33)-16));}while(blocked(px(u),py(u)));
 g.m[1]=(Mob){px(u),py(u),30};g.kind[1]=3;g.rival[1]=1+(partner+1)%25;
 g.rival_stage[1]=n(3);
 int oldx=world.col*200+g.m[1].x,oldy=world.row*180+g.m[1].y;
 move_hero(dx,dy);
 expect(world.slide,13,1);
 expect(world.col*200+g.m[1].x,oldx,2);expect(world.row*180+g.m[1].y,oldy,4);
 move_hero(18*dx,18*dy);routes();
 int t=0;
 while(t++<600 && distance_to(&g.m[1])>121){
  chase(&g.m[1]);
  if(on_screen(g.m[1].x,g.m[1].y) && blocked(g.m[1].x,g.m[1].y)){expect(1,0,8);break;}
 }
 if(distance_to(&g.m[1])>121)expect(distance_to(&g.m[1]),121,16);
 expect(g.m[1].hp,30,32);
}
static unsigned daily_replay(unsigned seed,int day,int trace,int lab){
 srand(seed);for(int i=0;i<PARTNERS;i++)training[i]=lab;
 begin_run(partner,(Plan){DAILY,region,type,hard},day);
 expect(world.hard,0,1);
 unsigned result=world.map*25+g.partner;
 for(int t=0;t<85;t++){
  if(g.mode==BOOST)choose((trace+t)%g.offer_count);
  if(t%17==0)move_hero(0,((trace>>(t/17))&1)?10:-10);
  tick(0);
  result=result*31u+g.hp*37u+g.kills+g.level*17u+g.xp+world.seed;
  if(g.mode==LOST)break;
 }
 for(int i=1;i<COUNT;i++)result=result*31u+g.m[i].x*3u+g.m[i].y+g.rival[i];
 for(int i=0;i<PARTNERS;i++)training[i]=0;
 return result;
}
static void daily_case(int trial){
 int day=20000+trial/32,trace=trial%32;
 variant=trace;
 unsigned a=daily_replay(state,day,trace,0);
 unsigned b=daily_replay(~state,day,trace,5);
 expect(a==b,1,2);
}
static void rift_case(void){
 int modes[]={CLASSIC,MEGA,FUSION,SHORE,EXTRACT,RANDOM_RUN};
 boot(modes[n(6)]);
 g.level=1+n(20);g.xp=xp_needed()+n(4);
 world.col=n(81)-40;world.row=n(81)-40;map_load(world.map);
 place(1,1+n(60));g.rival[1]=1+n(25);g.rival_stage[1]=n(3);
 Mob chased=g.m[1];
 int map=world.map,x=world.col,y=world.row,rival=g.rival[1],stage=g.rival_stage[1];
 enter_rift(type);expect(world.map,12+type,1);
 expect(live_count(),1,2);
 collect();expect(g.mode,BOOST,4);
 choose(n(g.offer_count));
 int hp=g.maxhp,used=g.used,level=g.level,won=n(2),xp=g.xp;
 uint8_t ranks[CARDS];memcpy(ranks,g.rank,sizeof ranks);
 variant=won;leave_rift(won);
 expect(g.level,level,8);expect(g.maxhp,hp,16);expect(g.used,used,32);
 expect(g.xp,xp+(won && !expedition()?10:0),64);
 expect(memcmp(ranks,g.rank,sizeof ranks)==0,1,128);
 expect(world.map==map && world.col==x && world.row==y,1,256);
 expect(g.m[1].hp==chased.hp && g.m[1].x==chased.x && g.m[1].y==chased.y &&
        g.rival[1]==rival && g.rival_stage[1]==stage,1,512);
}
static void recycled_case(void){
 boot(QUICK);
 const int shots[]={EMBER,WATER,SHOCK};
 int kind=shots[n(3)];
 g.level=2+n(19);
 g.ticks=10+n(300);world.elapsed=g.ticks;
 // Two attacks on a low-HP target in one combat() pass. The ranged shot
 // is spawned first, then a close-range move kills the same target.
 int hp=1+n(3),x=n(29)-14,y=(12+n(15))*(n(2)?1:-1);
 g.m[1]=(Mob){x,y,hp};g.max_enemy[1]=hp;g.kind[1]=3;
 g.rank[kind]=1+n(5);g.rank[VINE]=1+n(5);
 g.used=2;g.slots[0]=kind;g.slots[1]=VINE;g.spawn_in=variant=n(11);
 combat();expect(g.kills,1,1);
 g.ticks++;routes();tide();
 expect(g.m[1].hp>0,variant==0,2);
 combat();
 // A projectile should expire with its target, even when the slot is recycled.
 expect(g.bolts[0].ttl,0,4);
}
static void rival_case(void){
 int modes[]={QUICK,ENDLESS,CAVE,JUDGMENT,CLASSIC,MEGA,SHORE,FUSION};
 boot(modes[n(8)]);
 g.wave=variant=1+n(9);world.phase=n(2100);world.elapsed=n(7800);
 int progress=world.judgment && world.phase/300+1>g.wave?world.phase/300+1:g.wave;
 int stage=(progress>=3)+(progress>=5);
 routes();unsigned seen=0;
 for(int j=0;j<(partner==3?24:23);j++){
  spawn(1,n(32));int p=g.rival[1]-1;
  expect(g.m[1].hp>0,1,1);
  if(p<0 || p>=25){expect(0,1,2);break;}
  expect(p==partner || p==3 || ((seen>>p)&1),0,4);
  seen|=1u<<p;
  expect(g.rival_stage[1],stage,8);
  const int types[]={E_FIRE,E_GRASS,E_WATER,E_ELECTRIC};
  expect(enemy_element(1),types[base_type(p)],16);
  g.m[1].hp=0;spawn(1,n(32));
  expect(!g.rival[1] && !g.rival_stage[1],1,32);g.m[1].hp=0;
 }
 expect(g.rivals_left==0,1,64);
}
static void ranged_case(void){
 boot(QUICK);
 int r=n(25);if(r==3)r=4;
 int x=(44+n(40))*(n(2)?1:-1),y=n(11)-5;
 int i=1+n(23);g.rival[i]=r+1;g.m[i]=(Mob){x,y,50};g.kind[i]=3;
 int how=variant=n(5);
 expect(aim_enemy(i),1,1);
 if(how==1)g.m[i].x++;
 if(how==2)terrain[4]=(Block){x/2,0,3,3};
 if(how==3)g.guard=40;
 if(how==4)move_hero(0,14);
 for(int j=0;j<12;j++)enemy_shots();
 expect(g.shot_in.travel,how!=1,2);
 while(g.shot_in.travel)enemy_shots();
 int atk=base_type(r),def=base_type(partner);
 int dmg=how==0?1+(def==(atk+1)%3):0;
 expect(g.maxhp-g.hp,dmg,4);
 if(!how)expect(g.guard,(def<3 && atk==(def+1)%3)?18:12,8);
}
static void transition_case(void){
 int modes[]={QUICK,CLASSIC,ENDLESS,EXTRACT,SHORE,CAVE,JUDGMENT,TRAINING};
 variant=n(8);boot(modes[variant]);
 g.level=1+n(40);g.hp=1+n(g.maxhp);
 if(expedition()){
  const int windows[]={1800,4200,6600,9000,10800};
  int k=n(5);world.elapsed=windows[k];world.hold=0;
  g.x=n(13)-6;g.y=55+n(13)-6;
  int need=k==4?80:50;
  for(int i=1;i<need;i++){expedition_tick();world.elapsed++;}
  expect(g.mode,RUN,1);expedition_tick();expect(g.mode,WON,2);
 }else if(world.mode==QUICK){
  g.wave=6;g.ticks=2100;
  g.x=n(91)-45;g.y=n(21)-10;
  if(blocked(g.x,g.y))g.x=0;
  routes();tide();
  expect(g.finale && g.m[0].hp==enemy_health(420),1,4);
  hit(0,99999);expect(g.mode,WON,8);
 }else if(world.mode==ENDLESS){
  g.wave=4+5*n(20);world.phase=600;routes();tide();
  expect(g.wave%5==0 && g.m[0].hp>0,1,16);
 }else if(world.mode==CAVE){
  g.wave=2+3*n(14);world.phase=750;world.remaining=0;tide();
  expect(g.wave%3==0 && g.m[0].hp>0,1,32);
 }else{
  if(world.mode!=JUDGMENT){world.elapsed=17999;world.cycling=false;tide();}
  if(world.mode==CLASSIC && world.map<4){
   expect(g.finale && g.m[0].hp>0,1,64);
   hit(0,99999);expect(g.mode,WON,128);
  }else{
   expect(world.judgment,1,256);
   hit(0,99999);expect(g.m[0].hp,g.boss_hp,512);
  }
 }
}
static void test(int key){
 unsigned seed=0x8ad71051u+key*2654435761u;
 state=seed;srand(seed);errors=variant=expected=observed=0;
 partner=n(25);region=n(13);hard=n(4);type=n(18);
 memset(waypoint,0,sizeof waypoint);memset(exits,0,sizeof exits);exit_cursor=0;
 int suite=key/90000;
 switch(suite){
  case 0:damage_case();break;
  case 1:level_case();break;
  case 2:special_case();break;
  case 3:pursuit_case();break;
  case 4:daily_case(key%90000);break;
  case 5:rift_case();break;
  case 6:recycled_case();break;
  case 7:rival_case();break;
  case 8:ranged_case();break;
  case 9:transition_case();break;
 }
 printf("%d,%d,%u,%d,%d,%d,%d,%d\n",key,suite,seed,world.mode,variant,observed,expected,errors);
}
int main(int argc,char **argv){
 if(argc==2){test(atoi(argv[1]));return 0;}
 if(argc!=3)return 2;
 int shard=atoi(argv[1]),stride=atoi(argv[2]);
 for(int k=shard;k<900000;k+=stride)test(k);
 return 0;
}
