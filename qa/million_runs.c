// 100,000 matched simulation cases. Build against the unmodified Time 2 code.
#define main original_balance_main
#include "balance.c"
#undef main
#include <string.h>
static unsigned mix(unsigned x){
 x^=x>>16;x*=0x7feb352du;x^=x>>15;x*=0x846ca68bu;return x^(x>>16);
}
static void trial(int key){
 int policy=key%4,group=key/4,region,type,partner,mode,hard;
 if(group<10000){
  mode=QUICK;hard=group%4;partner=(group/4)%25;region=(group/100)%13;type=0;
 }else if(group<19000){
  int n=group-10000;
  mode=RIFT;hard=n%4;partner=(n/4)%25;type=n/100%18;region=0;
 }else if(group<24000){
  int n=group-19000;
  const int other[]={CLASSIC,ENDLESS,MEGA,CAVE,EXTRACT,SHORE,JUDGMENT,FUSION,TRAINING,RANDOM_RUN};
  mode=other[n/500];hard=n%4;partner=n/4%25;region=(n/100+partner)%13;type=(n/100+partner)%18;
 }else{mode=DAILY;region=type=partner=hard=0;}
 unsigned seed=mix(73421u+group/4);
 int day=20000+group;
 srand(seed);
 begin_run(partner,(Plan){mode,region,type,hard},day);
 // Each case starts with a clean route cache and no trained HP.
 memset(waypoint,0,sizeof waypoint);memset(exits,0,sizeof exits);exit_cursor=0;
 int map=world.map,who=g.partner,dx=1,dy=1;
 int until=mode==QUICK?3000:mode==RIFT?1201:3000;
 int n=0,first=0,e1=0,e2=0,casts=0,hits=0,final=0,errors=0,trips=0;
 int boss_hp=0,prev_level=1;
 while(n<until && (g.mode==RUN || g.mode==BOOST)){
  if(g.mode==BOOST){
   if(g.offer_count<1 || g.offer_count>3){errors|=1;break;}
   pick_card();
   if(g.mode!=RUN){errors|=1;break;}
  }
  int dir=0;
  if(policy){
   if(g.x>=39)dx=-1;
   if(g.x<=-39)dx=1;
   if(g.y>=32)dy=-1;
   if(g.y<=-32)dy=1;
   dir=dx;
   if(expedition() && pad_window()){
    dir=g.x>3?-1:g.x< -3?1:0;
    if(n%3==0 && abs(g.y-55)>5)move_hero(0,g.y<55?10:-10);
   }else if(policy>=2 && g.warning && world.windup-g.warning>=3){
    int age=world.windup-g.warning;dir=0;
    if(in_warning()){
     if(hazard()==1){if(age>=6)dir=g.hazard_x>0?-1:1;}
     else if(age%3==0)move_hero(0,g.hazard_y>0?-10:10);
    }
   }else if(n%15==0)move_hero(0,dy*10);
   if(policy==3 && !g.special.cool && n%10==1 && has_special(g.special.selected)){
    int first_id=g.special.selected,id=first_id;
    do{
     id=next_special(id,1);
     if(first_target(id)>=0){casts+=fire_special(id);break;}
    }while(id!=first_id);
   }
  }
  int hp=g.hp,rift=world.rift;
  tick(dir);n++;
  if(!rift && world.rift)trips++;
  hits+=g.hp<hp;
  if(g.level>1 && !first)first=n;
  if(g.level>=5 && !e1)e1=n;
  if(g.level>=10 && !e2)e2=n;
  if(g.finale && !final){final=n;boss_hp=g.boss_hp;}
  if((g.mode==RUN || g.mode==BOOST) && (blocked(g.x,g.y)||!on_screen(g.x,g.y)))errors|=2;
  if(g.hp>g.maxhp || (g.hp<1 && g.mode!=LOST))errors|=4;
  if(g.used>SLOTS || g.used<1 || g.special.cool>RECHARGE)errors|=8;
  if(g.level<prev_level || g.xp<0 || g.partner!=who)errors|=16;
  if(world.hard<0 || world.hard>3 || world.map<0 || world.map>30)errors|=32;
  if(g.finale && !g.m[0].hp && g.mode==RUN)errors|=64;
  if(world.judgment && g.m[0].hp!=g.boss_hp)errors|=128;
  prev_level=g.level;
 }
 printf("%d,%d,%d,%u,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d\n",
 key,mode,policy,seed,day,who,g.hero,map,type,hard,world.hard,n,g.mode==WON,g.mode==LOST,
 g.level,first,e1,e2,g.wave,final,boss_hp,g.kills,casts,hits,g.hp,g.maxhp,trips,errors);
}
int main(int argc,char **argv){
 if(argc!=3)return 2;
 int shard=atoi(argv[1]),stride=atoi(argv[2]);
 for(int k=shard;k<100000;k+=stride)trial(k);
 return 0;
}
