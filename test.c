#include <assert.h>
#include <stdio.h>
#include "src/c/game.h"
int main(int argc,char **argv){
 bool idle=argc>1 && argv[1][0]=='i';
 // A partner can learn moves of any type. Impacts must follow the move,
 // even when a different move has been fired in the meantime.
 for(int hero=0;hero<4;hero++)for(int id=0;id<HEALTH;id++){
  start(hero);g.used=0;g.rank[id]=1;
  g.m[1]=(Mob){25,0,100};
  cast(id);
  assert(g.cast_move==id && g.cast_dir==3);
  if(id==VINE || id==BUBBLE || id==AURA)assert(g.bursts[id].ttl);
  else if(id==ROCK)assert(g.meteor==5);
  else assert(g.bolts[0].ttl && g.bolts[0].kind==id);
  for(int t=0;t<10 && !g.landed;t++)combat();
  assert(g.next_impact==1 && g.impacts[0].kind==id);
  assert(g.impacts[0].x==25 && g.impacts[0].y==0);
  assert(g.m[1].hp==100-move_damage(id));
  for(int t=0;t<6;t++)combat();
  assert(!g.impacts[0].ttl && !g.bursts[id].ttl);
 }
 start(2);g.used=0;g.m[1]=(Mob){20,0,100};
 g.rank[EMBER]=g.rank[BUBBLE]=g.rank[AURA]=1;
 cast(EMBER);cast(BUBBLE);cast(AURA);
 assert(g.bursts[BUBBLE].ttl && g.bursts[AURA].ttl);
 combat();combat();
 assert(g.impacts[0].kind==BUBBLE && g.impacts[1].kind==AURA && g.impacts[2].kind==EMBER);
 const int old_ticks[]={6,6,5,4,22,15,18};
 const int old_power[]={5,6,4,3,4,3,8};
 for(int id=0;id<HEALTH;id++){
  for(int rank=1;rank<=MAX_RANK;rank++){
   g.rank[id]=rank;
   assert(move_damage(id)<old_power[id]+2*(rank-1));
   for(int haste=0;haste<=MAX_RANK;haste++){
    g.rank[HASTE]=haste;
    assert(cooldown(id)>(old_ticks[id]*(100-7*haste-(rank>=3?15:0))+50)/100);
   }
  }
 }
 start(0);
 tick(0);assert(g.x==0 && g.y==0);
 move_hero(0,-10);assert(g.y==-10 && !g.x);
 move_hero(0,10);assert(!g.y && !g.x);
 tick(-1);assert(g.x==-4 && !g.y);
 tick(1);assert(!g.x && !g.y);
 for(int sign=-1;sign<=1;sign+=2){
  start(0);move_hero(0,sign*100);assert(g.y==sign*LIMIT_Y);
  move_hero(sign*100,0);assert(g.x==sign*(terrain[1].x-16));
  start(0);move_hero(sign*terrain[5].x,0);move_hero(0,-sign*50);
  assert(g.y==-sign*(-terrain[5].y-12));
 }
 start(0);move_hero(-100,0);assert(g.x==terrain[6].x+terrain[6].w+7);
 move_hero(0,-25);move_hero(-40,0);assert(g.x==-LIMIT_X);
 g.mode=PAUSE;move_hero(4,-10);assert(g.x==-LIMIT_X && g.y==-25);
 start(0);move_hero(30,0);routes();
 g.m[1]=(Mob){30,-55,1};
 for(int i=0;i<110;i++){
  chase(&g.m[1]);assert(!blocked(g.m[1].x,g.m[1].y));
 }
 assert(g.m[1].x==30 && g.m[1].y==0);
 wallet=14;assert(!train(0));wallet=15;assert(train(0)&&wallet==0);
 start(0);assert(g.hp==11);training[0]=0;
 start(0);g.wave=3;g.ticks=WAVE_TICKS*3-1;tick(0);
 assert(g.wave==4 && g.m[0].hp>0);
 hit(0,500);assert(g.mode==RUN);
 g.ticks=WAVE_TICKS*WAVES-1;g.wave=6;tick(0);
 assert(g.finale);hit(0,500);assert(g.mode==WON);
 start(0);g.hp=1;g.m[1]=(Mob){0,5,3};tick(0);assert(g.mode==LOST);
 for(int h=0;h<4;h++){
  int wins=0,levels=0,kills=0,openings=0;
  for(int i=0;i<40;i++){
   srand(i);start(h);
   while(g.mode==RUN||g.mode==BOOST){
    if(g.mode==BOOST){
     int c=0;
     for(int j=0;j<g.offer_count;j++){
      int id=g.offers[j];assert(id<CARDS && g.rank[id]<MAX_RANK);
      if((g.hp<5 && id==HEALTH)||(g.used<4 && id<HEALTH && !g.rank[id]))c=j;
     }
     choose(c);assert(g.used<=4);
    }
    if(!idle && g.ticks%20==0)move_hero(0,g.ticks%40?10:-10);
    tick(idle?0:(g.ticks%40<20?1:-1));
    assert(!blocked(g.x,g.y) && g.ticks<4000);
    for(int j=0;j<COUNT;j++)if(g.m[j].hp)assert(!blocked(g.m[j].x,g.m[j].y));
   }
   wins+=g.mode==WON;levels+=g.level;kills+=g.kills;openings+=g.wave>1;
  }
  printf("%s partner %d passed wave 1 %d/40 wins %d/40 average levels %d KOs %d\n",idle?"idle":"moving",h,openings,wins,levels/40,kills/40);
 }
}
