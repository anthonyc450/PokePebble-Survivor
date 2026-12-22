#include <stdio.h>
#include <assert.h>
#include "../src/c/game.h"

// A repeatable ordinary build. Pick a mix of special boons, regular
// attacks and stats. This player has no Lab points or advance map knowledge.
static void pick_card(void){
 int best=-1,choice=0;
 for(int j=0;j<g.offer_count;j++){
  int id=g.offers[j],value=10;
  if(id==HEALTH)value=g.hp<=g.maxhp/2?100:30;
  else if(id==POWER)value=65;
  else if(id==HASTE)value=42;
  else if(id<HEALTH)value=!g.rank[id]?78:50;
  else if(id>=BOON_BASE)value=(g.level==2 || g.level==3 || g.level%6==0)?85:8;
  if(value>best){best=value;choice=j;}
 }
 choose(choice);
}
static void play(int mode,int partner,int hard,int seed,int idle){
 srand(seed*131+partner*13+3);
 begin_run(partner,(Plan){mode,seed%9,seed%18,hard},seed+20200);
 int levels[6]={0},checkpoints[]={300,600,1800,3000,6000,12000};
 int first=0,second=0,shots=0,hits=0,n=0,dx=1,dy=1;
 while(n<18600 && (g.mode==RUN || g.mode==BOOST)){
  if(g.mode==BOOST){
   if(!first)first=n;
   else if(!second)second=n;
   pick_card();
  }
  int move=0;
  if(idle!=1){
   if(g.x>=39)dx=-1;
   if(g.x<=-39)dx=1;
   if(g.y>=32)dy=-1;
   if(g.y<=-32)dy=1;
   move=dx;
   if(idle==2 && g.warning && world.windup-g.warning>=3){
    // A 300 ms reaction, then two vertical taps or a horizontal hold.
    int age=world.windup-g.warning;
    move=0;
    if(in_warning()){
     if(hazard()==1){
      if(age>=6)move=g.hazard_x>0?-1:1;
     }else if(age%3==0)move_hero(0,g.hazard_y>0?-10:10);
    }
   }else if(n%15==0)move_hero(0,dy*10);
   if(!g.special.cool && n%10==1 && has_special(g.special.selected)){
    int id=next_special(g.special.selected,1);
    for(int j=0;j<SPECIAL_COUNT;j++){
     if(first_target(id)>=0){if(fire_special(id))shots++;break;}
     id=next_special(id,1);
     if(id==g.special.selected && first_target(id)<0)break;
    }
   }
  }
  int hp=g.hp;
  tick(move);
  n++;
  if(g.hp<hp)hits++;
  for(int k=0;k<6;k++)if(n==checkpoints[k])levels[k]=g.level;
  assert(!blocked(g.x,g.y));
 }
 printf("%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d\n",
  mode,partner,hard,seed,idle,n,g.mode==WON,g.level,g.kills,shots,hits,first,second,
  levels[0],levels[1],levels[2],levels[3],levels[4],levels[5],g.wave);
}
int main(int argc,char **argv){
 assert(argc==5);
 int mode=atoi(argv[1]),hard=atoi(argv[2]),count=atoi(argv[3]),idle=atoi(argv[4]);
 puts("mode,hero,hard,seed,idle,ticks,won,level,kills,casts,hits,first,second,l30,l60,l180,l300,l600,l1200,wave");
 for(int seed=0;seed<count;seed++)for(int h=0;h<4;h++)play(mode,h,hard,seed,idle);
}
