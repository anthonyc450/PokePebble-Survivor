#include <assert.h>
#include <stdio.h>
#include "src/c/game.h"

static void boot_special(int hero,int mode){
 begin_run(hero,(Plan){mode,0,0,0},20319);
 memset(g.m,0,sizeof g.m);
 assert(g.special.selected==SPECIAL_COUNT && !g.special.cool);
 assert(next_special(0,1)==SPECIAL_COUNT);
 for(int i=0;i<SPECIAL_COUNT;i++)assert(!has_special(i));
}
static void next_draft(void){
 g.xp=xp_needed();
 for(int t=0;t<=60 && g.mode==RUN;t++)collect();
 assert(g.mode==BOOST);
}
static void earn(int id){
 // Reach a real level-up and choose the requested boon. Skip other offers.
 for(int n=0;n<SPECIAL_COUNT;n++){
  next_draft();
  int rank=g.rank[BOON_BASE+id],used=g.used;
  for(int j=0;j<g.offer_count;j++)if(g.offers[j]==BOON_BASE+id){
   choose(j);
   assert(g.mode==RUN && has_special(id) && g.used==used);
   assert(g.rank[BOON_BASE+id]==rank+1);
   return;
  }
  choose(0);
  assert(g.rank[BOON_BASE+id]==rank);
 }
 assert(0 && "Missing boon in rotation");
}
int main(void){
 for(int mode=0;mode<MODES;mode++)for(int h=0;h<4;h++)for(int id=0;id<SPECIAL_COUNT;id++){
  if(mode==RIFT && (id==CHARM || id==CIRCLE_THROW))continue;
  boot_special(h,mode);
  g.m[1]=(Mob){g.x+25,g.y,100};
  for(int i=0;i<SPECIAL_COUNT;i++){
   assert(!fire_special(i) && !g.special.cool && !g.special.miss && !g.landed);
   assert(g.m[1].hp==100 && !special_power(i));
  }
  earn(id);
  assert(g.special.selected==id && !g.special.cool);
  assert(next_special(id,-1)==id && next_special(id,1)==id);
  for(int i=0;i<SPECIAL_COUNT;i++)if(i!=id){
   assert(!has_special(i) && !fire_special(i) && g.m[1].hp==100);
  }
  g.m[1].hp=0;
  assert(!fire_special(id) && !g.special.cool && g.special.miss);
  g.m[1]=(Mob){g.x+25,g.y,100};
  int before=g.m[1].hp;
  g.mode=SPECIAL;
  assert(!fire_special(id));
  tick(1);
  assert(g.ticks==0 && g.m[1].hp==before);
  g.mode=RUN;
  assert(fire_special(id) && !g.special.miss && g.special.ttl);
  assert(g.special.selected==id && g.special.cool==RECHARGE);
  if(id<VENOSHOCK)assert(g.landed && g.m[1].hp<before && g.impacts[0].kind==id);
  int other=(id+1)%SPECIAL_COUNT;
  if(mode==RIFT && other==CIRCLE_THROW)other=SCALE_SHOT;
  earn(other);
  assert(next_special(id,1)==other);
  assert(next_special(other,-1)==id);
  g.mode=SPECIAL;tick(0);assert(g.special.cool==RECHARGE);
  g.mode=RUN;
  for(int t=0;t<RECHARGE;t++){
   assert(!fire_special(other));
   special_tick();
  }
  g.m[1]=(Mob){g.x-15,g.y,100};
  assert(!g.special.cool && !g.special.ttl && fire_special(id));
 }
 puts("13 modes x 4 partners, all eligible boons, fresh locks, unlock, skip, pause and recharge passed");
 boot_special(0,QUICK);earn(HEAT_WAVE);
 g.m[1]=(Mob){10,0,100};g.m[2]=(Mob){-40,0,100};g.m[3]=(Mob){85,86,100};
 assert(fire_special(HEAT_WAVE));
 assert(g.m[1].hp==91 && g.m[2].hp==91 && g.m[3].hp==100);
 boot_special(1,QUICK);earn(LEAF_STORM);
 g.m[1]=(Mob){20,0,100};g.m[2]=(Mob){85,0,100};
 assert(fire_special(LEAF_STORM));
 g.x=45;
 for(int i=0;i<15;i++)special_tick();
 assert(g.m[1].hp==91 && g.m[2].hp==94);
 boot_special(2,QUICK);earn(HYDRO_PUMP);
 g.m[1]=(Mob){20,20,100};g.m[2]=(Mob){70,70,100};
 g.m[3]=(Mob){-60,-60,100};g.m[4]=(Mob){40,72,100};
 assert(fire_special(HYDRO_PUMP));
 assert(g.m[1].hp==86 && g.m[2].hp==86 && g.m[3].hp==100 && g.m[4].hp==100);
 boot_special(3,QUICK);earn(THUNDERBOLT);
 for(int i=1;i<=5;i++)g.m[i]=(Mob){i*16,0,100};
 assert(fire_special(THUNDERBOLT) && g.special.links==4);
 for(int i=1;i<=5;i++)assert(g.m[i].hp==(i==5?100:92));
 puts("Nova, moving orbit, piercing jet and four-target chain passed");
 boot_special(0,CLASSIC);
 for(int j=0;j<SPECIAL_COUNT;j++){next_draft();choose(2);}
 for(int id=0;id<SPECIAL_COUNT;id++)assert(has_special(id));
 g.x=98;g.m[1]=(Mob){102,0,100};
 for(int id=0;id<SPECIAL_COUNT;id++)assert(!fire_special(id) && !g.special.cool);
 g.m[2]=(Mob){90,0,3};
 assert(fire_special(HEAT_WAVE) && g.coins==1 && g.m[1].hp==100);
 move_hero(4,0);assert(world.col==1 && !g.special.ttl && g.special.cool);
 enter_rift(1);
 for(int i=0;i<RECHARGE;i++)special_tick();
 assert(fire_special(HYDRO_PUMP));leave_rift(true);
 assert(g.special.cool==RECHARGE && !g.special.ttl && g.special.selected==HYDRO_PUMP);
 boot_special(1,JUDGMENT);earn(HEAT_WAVE);
 g.m[0]=(Mob){0,10,9999};assert(!fire_special(HEAT_WAVE));
 boot_special(2,QUICK);earn(HYDRO_PUMP);
 g.finale=true;g.m[0]=(Mob){30,0,10};
 assert(fire_special(HYDRO_PUMP) && g.mode==WON && g.coins==20);
 puts("Panel boundaries, temporary rifts, immunity, boss victory and rewards passed");
 for(int h=0;h<4;h++){
  boot_special(h,QUICK);
  unsigned offered=0;
  for(int k=0;k<SPECIAL_COUNT;k++){
   next_draft();
   assert(g.offer_count==3 && g.offers[2]>=BOON_BASE && g.offers[2]<CARDS);
   if(!k)assert(g.offers[2]==BOON_BASE+h);
   if(k==1)assert(g.offers[2]>=BOON_BASE+VENOSHOCK);
   offered|=1u<<(g.offers[2]-BOON_BASE);
   choose(0);
   assert(g.special.selected==SPECIAL_COUNT);
  }
  assert(offered==((1u<<SPECIAL_COUNT)-1));
  earn(h);
  int base=special_power(h);
  for(int r=2;r<=MAX_RANK;r++){
   // Pick each newly offered special until the starter returns.
   int wait=0;
   while(g.rank[BOON_BASE+h]<r){
    assert(++wait<=SPECIAL_COUNT);
    next_draft();
    int pick=0;
    for(int n=0;n<g.offer_count;n++)if(g.offers[n]==BOON_BASE+h)pick=n;
    choose(pick);
   }
   assert(special_power(h)==base+r-1);
  }
  for(int k=0;k<4;k++){
   next_draft();
   for(int i=0;i<g.offer_count;i++)assert(g.offers[i]!=BOON_BASE+h);
   choose(0);
  }
 }
 boot_special(3,QUICK);
 memset(g.rank,MAX_RANK,sizeof g.rank);g.rank[BOON_BASE]=0;
 draft();assert(g.offer_count==1 && g.offers[0]==BOON_BASE);
 choose(1);assert(g.mode==BOOST && !has_special(HEAT_WAVE));
 choose(0);assert(has_special(HEAT_WAVE));
 puts("Passing boons, partner rotation, independent ranks, rank caps and last card passed");
 for(int hard=0;hard<4;hard++)for(int t=0;t<18;t++){
  begin_run(2,(Plan){RIFT,0,t,hard},20319);
  int threshold=g.boss_hp-g.boss_hp*70/100;
  hit(0,threshold-1);collect();assert(g.mode==RUN && g.xp==xp_needed()-1);
  hit(0,1);collect();assert(g.mode==BOOST && g.level==2 && !has_special(HYDRO_PUMP));
  choose(2);assert(has_special(HYDRO_PUMP) && !has_special(HEAT_WAVE));
  hit(0,1);collect();assert(g.mode==RUN && !g.xp);
  hit(0,g.m[0].hp-g.boss_hp/2);
  for(int t=1;t<39;t++){collect();assert(g.mode==RUN);}
  collect();
  assert(g.mode==BOOST && g.level==3 && g.offers[2]==BOON_BASE+ROLLOUT);
  choose(2);
  hit(0,g.m[0].hp-g.boss_hp*30/100);
  for(int t=0;t<40;t++)collect();
  assert(g.mode==BOOST && g.level==4 && g.offers[2]==BOON_BASE+TAILWIND);
  choose(2);
  int hp=g.maxhp;
  hit(0,g.m[0].hp-g.boss_hp*15/100);
  for(int t=0;t<40;t++)collect();
  assert(g.mode==BOOST && g.level==5 && g.maxhp==hp+1 && growth(g.level)==1);
  choose(2);hit(0,1);collect();assert(g.mode==RUN && !g.xp);
 }
 for(int hero=0;hero<4;hero++){
  begin_run(hero,(Plan){RIFT,0,0,0},20319);
  for(int j=0;j<16;j++){
   next_draft();
   assert(g.offers[2]!=BOON_BASE+CHARM && g.offers[2]!=BOON_BASE+CIRCLE_THROW);
   choose(2);
  }
 }
 begin_run(0,(Plan){JUDGMENT,0,0,0},20319);
 for(int n=1;n<=160;n++){
  tide();collect();
  // Without kills the first two cards cost seven and nine survival seconds.
  if(n==70 || n==160){assert(g.mode==BOOST);choose(2);}
  assert(g.mode==RUN);
 }
 assert(g.level==3 && has_special(HEAT_WAVE) && has_special(VENOSHOCK));
 assert(g.m[0].hp==g.boss_hp);
 puts("Judgment survival XP and boss-only boon exclusions passed");
 boot_special(0,CLASSIC);
 enter_rift(0);earn(HEAT_WAVE);leave_rift(false);
 assert(has_special(HEAT_WAVE) && !has_special(LEAF_STORM));
 puts("All 18 rifts at 4 difficulties and temporary rift return passed");
}
