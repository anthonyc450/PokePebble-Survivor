#pragma once
// Durations in tenths of a second, including the visible release frame.
static const uint8_t special_life[SPECIAL_COUNT]={7,15,7,7,12,36,25,11,40,40,7,36,24,14,40,18};

static bool has_special(int id){
 return id>=0 && id<SPECIAL_COUNT && g.rank[BOON_BASE+id]>0;
}
static int next_special(int current,int dir){
 for(int i=0;i<SPECIAL_COUNT;i++){
  current=(current+dir+SPECIAL_COUNT)%SPECIAL_COUNT;
  if(has_special(current))return current;
 }
 return SPECIAL_COUNT;
}
static int special_at_rank(int id,int rank){
 static const uint8_t base[]={9,3,14,8,7,12,9,13,2,6,10,3,10,11,3,8};
 return base[id]+rank-1;
}
static int special_power(int id){
 return has_special(id)?special_at_rank(id,g.rank[BOON_BASE+id]):0;
}
static int special_target(int x,int y,int radius,unsigned skipped){
 int best=-1,limit=radius*radius;
 for(int i=0;i<COUNT;i++){
  Mob m=g.m[i];
  if(!vulnerable(i) || (skipped&(1u<<i)) || !on_screen(m.x,m.y))continue;
  int d=range2(m.x-x,m.y-y);
  if(d<=limit){best=i;limit=d;}
 }
 return best;
}
static int first_target(int id){
 if(!has_special(id))return -1;
 // The screen diagonal bounds the two long-range attacks.
 int range=id==HEAT_WAVE?HEAT_RANGE:id==LEAF_STORM?LEAF_RANGE:270;
 return special_target(g.x,g.y,range,(id==CHARM || id==CIRCLE_THROW)?1u:0u);
}
static void special_sweep(int id){
 int r=id==LEAF_STORM?LEAF_RANGE:HEAT_RANGE;
 for(int i=0;i<COUNT;i++){
  Mob *m=&g.m[i];
  if(!vulnerable(i) || !on_screen(m->x,m->y))continue;
  if(distance_to(m)<=r*r)strike(i,special_power(id),id==LEAF_STORM?VINE:EMBER);
 }
}
#include "moves12.h"
static bool fire_special(int id){
 Special *s=&g.special;
 if(g.mode!=RUN || s->cool || !has_special(id))return false;
 int target=first_target(id);
 if(target<0){s->miss=10;return false;}
 *s=(Special){.selected=id,.cool=RECHARGE,.ttl=special_life[id]};
 s->x[0]=g.x;s->y[0]=g.y;
 int dx=g.m[target].x-g.x,dy=g.m[target].y-g.y;
 g.shot=2;g.cast_move=id;
 g.cast_dir=abs(dx)>abs(dy)?(dx<0?1:3):(dy<0?2:0);
 if(id>=VENOSHOCK){
  start_pack_move(target,dx,dy);
 }else if(id==HEAT_WAVE || id==LEAF_STORM){
  special_sweep(id);
 }else if(id==HYDRO_PUMP){
  // Project a 26-pixel-wide jet along the nearest enemy's direction.
  if(!dx && !dy)dy=-1;
  int scale=abs(dx)>abs(dy)?abs(dx):abs(dy);
  s->x[1]=g.x+dx*270/scale;s->y[1]=g.y+dy*270/scale;
  for(int i=0;i<COUNT;i++){
   Mob *m=&g.m[i];
   if(!vulnerable(i) || !on_screen(m->x,m->y))continue;
   int x=m->x-g.x,y=m->y-g.y;
   if(x*dx+y*dy<0)continue;
   int cross=x*dy-y*dx;
   if((int64_t)cross*cross<=169*(dx*dx+dy*dy))strike(i,special_power(id),WATER);
  }
 }else{
  unsigned visited=0;
  for(int k=1;k<=4 && target>=0;k++){
   s->links=k;s->x[k]=g.m[target].x;s->y[k]=g.m[target].y;
   visited|=1u<<target;
   strike(target,special_power(id),SHOCK);
   target=special_target(s->x[k],s->y[k],CHAIN_RANGE,visited);
  }
 }
 return true;
}
static void special_tick(void){
 Special *s=&g.special;
 if(s->cool)s->cool--;
 if(s->locked_hint)s->locked_hint--;
 if(s->miss)s->miss--;
 if(!s->ttl)return;
 --s->ttl;
 if(s->selected>=VENOSHOCK)advance_pack_move();
 else if(s->ttl && s->selected==LEAF_STORM && s->ttl%5==0)special_sweep(LEAF_STORM);
}
