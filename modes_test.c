#include <assert.h>
#include <stdio.h>
#include "src/c/game.h"
static void boot(int mode,int zone,int type,int hard){
 begin_run(0,(Plan){mode,zone,type,hard},20319);
 routes();
}
int main(void){
 for(int zone=0;zone<=RUINS;zone++){
  boot(CLASSIC,0,0,0);map_load(zone);routes();
  assert(!blocked(0,0) && !blocked(0,55) && !blocked(0,-55));
  for(int n=0;n<CELLS;n++){
   if(abs(px(n))<=95 && abs(py(n))<=85 && !blocked(px(n),py(n)) && dist[n]>=254){
    printf("Disconnected %d %d,%d\n",zone,px(n),py(n));return 2;
   }
  }
  for(int a=0;a<32;a++){
   spawn(1,a);assert(g.m[1].hp && !blocked(g.m[1].x,g.m[1].y));
   for(int k=0;k<250;k++)chase(&g.m[1]);
   if(distance_to(&g.m[1])){printf("stuck zone %d a %d x%d y%d\n",zone,a,g.m[1].x,g.m[1].y);return 1;}
  }
 }
 printf("All 31 layouts connected\n");
 for(int map=0;map<12;map++)for(int dir=0;dir<4;dir++){
  boot(CLASSIC,map,0,0);
  int dx=dir==0?1:dir==1?-1:0,dy=dir==2?1:dir==3?-1:0;
  spawn(1,dir*8);
  int hp=g.m[1].hp,x=g.m[1].x,y=g.m[1].y;
  move_hero(dx*400,dy*360);
  move_hero(dy*200,dx*180);
  assert(world.col==2*dx+dy && world.row==2*dy+dx);
  assert(g.x==0 && g.y==0 && g.m[1].hp==hp);
  assert(g.m[1].x+world.col*200==x && g.m[1].y+world.row*180==y);
  routes();
  for(int k=0;k<1200 && distance_to(&g.m[1]);k++){
   int prevx=g.m[1].x,prevy=g.m[1].y;
   chase(&g.m[1]);
   assert(abs(prevx-g.m[1].x)<=1 && abs(prevy-g.m[1].y)<=1);
  }
  if(distance_to(&g.m[1])){
   printf("pursuit failed map %d dir %d at %d,%d\n",map,dir,g.m[1].x,g.m[1].y);
   return 3;
  }
  move_hero(-dy*200,-dx*180);move_hero(-dx*400,-dy*360);
  assert(!world.col && !world.row && !g.x && !g.y);
 }
 puts("Multi-panel pursuit passed");
 for(int mode=0;mode<MODES;mode++)for(int hard=0;hard<=3;hard++){
  boot(mode,mode%12,mode%18,hard);
  assert(g.mode==RUN);
  for(int i=0;i<320 && g.mode!=WON && g.mode!=LOST;i++){
   if(g.mode==BOOST)choose(0);
   tick(i%40<20?1:-1);
   assert(!blocked(g.x,g.y));
  }
 }
 for(int n=0;n<4;n++){
  boot(CLASSIC,0,0,n);
  assert(enemy_health(100)==100+n*10);
  reward(100);assert(g.coins==100+n*20);
 }
 boot(CLASSIC,0,0,0);g.x=25;g.y=-52;
 for(int i=0;i<20;i++)landmarks();
 assert(world.hard==1);
 boot(CLASSIC,CYCLE,0,0);world.elapsed=2399;tick(0);assert(world.map==CRYSTAL);
 for(int k=0;k<18;k++){
  boot(RIFT,0,k,0);assert(world.map==TYPE_BASE+k && boss_art()==TYPE_BASE+k);
  hit(0,10000);tick(0);assert(g.mode==WON);
 }
 boot(RIFT,0,0,0);world.rift=1;tick(0);assert(g.mode==LOST);
 boot(CLASSIC,2,0,0);spawn(2,4);int x=g.m[2].x;
 enter_rift(1);hit(0,2000);tick(0);assert(!world.rift && world.map==2 && abs(g.m[2].x-x)<3);
 for(int i=0;i<9;i++){
  boot(CLASSIC,i,0,0);world.elapsed=17999;tick(0);
  if(i<4){assert(g.finale && hazard()==i);hit(0,10000);assert(g.mode==WON);}
  else {assert(world.judgment);hit(0,20000);assert(g.m[0].hp);}
 }
 boot(ENDLESS,0,0,0);world.phase=600;g.wave=4;tick(0);
 assert(g.wave==5 && g.m[0].hp && enemy_health(100)==120);
 world.phase=600;tick(0);assert(g.wave==5);reward(50);assert(!g.coins);
 boot(CAVE,0,0,0);g.wave=20;world.remaining=0;tick(0);assert(g.wave==21 && boss_art()==-1 && g.m[0].hp);
 boot(MEGA,0,0,0);assert(g.hp==12 && g.used==2 && enemy_health(100)==200);g.ticks=15000;assert(enemy_health(100)==300);
 boot(FUSION,0,0,0);assert(g.used==2 && g.slots[1]!=g.slots[0]);
 boot(DAILY,1,5,3);int partner=g.hero;int a=roll(10000);training[partner]=4;int hp=g.hp;
 boot(DAILY,4,6,0);assert(g.hero==partner && hp==g.hp && roll(10000)==a && !world.hard);
 for(int i=EXTRACT;i<=SHORE;i++){
  boot(i,0,0,0);g.x=25;expedition_tick();assert(g.coins>0);
  world.elapsed=1800;g.x=0;g.y=55;
  for(int k=0;k<50;k++)expedition_tick();
  assert(g.mode==WON);
 }
 boot(JUDGMENT,0,0,0);
 g.m[0].x=0;g.m[0].y=8;
 cast(EMBER);assert(!g.shot && !g.cool[EMBER]);
 strike(0,99,EMBER);assert(!g.landed && !g.next_impact);
 g.m[1]=(Mob){36,0,20};cast(EMBER);
 assert(g.bolts[0].ttl && g.bolts[0].target==1);
 boot(CLASSIC,0,0,0);g.x=95;g.m[1]=(Mob){105,0,10};
 area(g.x,g.y,30,10,BUBBLE);
 assert(g.m[1].hp==10 && !g.landed && !g.next_impact);
 puts("Mode rules, Judgment immunity and panel-safe targeting passed");
}
