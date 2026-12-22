#pragma once

// All points are in arena coordinates. Effects never advance the combat clock.
static void fx_line(GContext *c,int x,int y,int u,int v,GColor color){
 graphics_context_set_stroke_color(c,color);
 graphics_draw_line(c,GPoint(cx+x,cy+y),GPoint(cx+u,cy+v));
}
#ifdef PBL_PLATFORM_EMERY
static GPoint radial(int x,int y,int a,int r){
 return GPoint(x+ring[a&31]*r/44,y-ring[(a+8)&31]*r/44);
}
static void spark(GContext *c,int x,int y,int u,int v,int phase){
 int dx=u-x,dy=v-y;
 int bend=phase%2?4:-4;
 int ax=x+dx/3+(abs(dy)>abs(dx)?bend:0);
 int ay=y+dy/3+(abs(dy)<=abs(dx)?bend:0);
 int bx=x+2*dx/3-(abs(dy)>abs(dx)?bend:0);
 int by=y+2*dy/3-(abs(dy)<=abs(dx)?bend:0);
 fx_line(c,x,y,ax,ay,GOLD);
 fx_line(c,ax,ay,bx,by,GColorWhite);
 fx_line(c,bx,by,u,v,GOLD);
}
static void projectile(GContext *c,Bolt *b){
 int x=b->x,y=b->y,u=x-b->dx,v=y-b->dy;
 if(b->kind==EMBER){
  for(int j=4;j>=0;j--){
   int r=3-j/2;
   int flicker=j>1?(g.ticks+j)%3-1:0;
   box(c,x-b->dx*j/3-r,y-b->dy*j/3-r+flicker,2*r+1,2*r+1,j>1?RED:GColorOrange);
  }
  box(c,x-2,y-2,4,4,GOLD);box(c,x-1,y-1,2,2,GColorWhite);
 }else if(b->kind==WATER){
  for(int i=-1;i<=1;i++)
   fx_line(c,u+i,v-i,x+i,y-i,i?GColorVividCerulean:GColorWhite);
  graphics_context_set_fill_color(c,GColorElectricBlue);
  graphics_fill_circle(c,GPoint(cx+x,cy+y),3);
  box(c,x-1,y-2,2,2,GColorWhite);
  box(c,u-2,v+2,2,2,GColorElectricBlue);
  box(c,u+2,v-2,1,1,GColorWhite);
 }else if(b->kind==SHOCK){
  spark(c,u-b->dx/2,v-b->dy/2,x,y,g.ticks);
  box(c,x-3,y,7,1,GOLD);box(c,x,y-3,1,7,GColorWhite);
 }
}
static void vines(GContext *c,Effect e){
 int dx=e.x-g.x,dy=e.y-g.y;
 int span=abs(dx)+abs(dy)+1;
 int x=g.x,y=g.y;
 // Sweep from one side of the target to the other, then retract.
 int bend=(e.ttl*2-5)*5;
 for(int j=1;j<=8;j++){
  int side=bend*j*(8-j)/16;
  int u=g.x+dx*j/8-dy*side/span,v=g.y+dy*j/8+dx*side/span;
  fx_line(c,x,y+1,u,v+1,GColorBlack);
  fx_line(c,x,y,u,v,GColorInchworm);
  if(j==3||j==6){
   int sign=j==3?1:-1;
   fx_line(c,u,v,u+sign*4,v-4,GColorInchworm);
   box(c,u+sign*3-1,v-4,3,3,GColorGreen);
  }
  x=u;y=v;
 }
}
static void bubble_ring(GContext *c,Effect e){
 for(int i=0;i<8;i++){
  GPoint p=radial(e.x,e.y,4*i,(6-e.ttl)*11);
  int r=2+(i+e.ttl)%3;
  graphics_context_set_stroke_color(c,GColorElectricBlue);
  graphics_draw_circle(c,GPoint(cx+p.x,cy+p.y),r);
  box(c,p.x-1,p.y-r,2,1,GColorWhite);
  if(e.ttl<=2)box(c,p.x+3,p.y-5,1,2,GColorVividCerulean);
 }
}
static void discharge(GContext *c,Effect e){
 for(int i=0;i<8;i++){
  int a=i*4+e.ttl;
  GPoint p=radial(e.x,e.y,a,12);
  GPoint q=radial(e.x,e.y,a+1,33);
  spark(c,p.x,p.y,q.x,q.y,i+e.ttl);
  box(c,q.x-1,q.y-1,3,3,GOLD);
 }
}
static void rock_slide(GContext *c){
 if(g.meteor>1){
  int fall=g.meteor-1;
  graphics_context_set_stroke_color(c,GColorRajah);
  graphics_draw_circle(c,GPoint(cx+g.mx,cy+g.my),26);
  for(int i=-1;i<=1;i++){
   int x=g.mx+i*12,y=g.my-fall*(9+i*2)+i*3;
   fx_line(c,x,y-11,x,y-5,GColorRajah);
   paint(c,rocks[0][(fall+i+4)%4],x,y,1);
  }
 }
 Effect e=g.bursts[ROCK];
 if(e.ttl)for(int i=0;i<10;i++){
  GPoint p=radial(e.x,e.y,i*3,(5-e.ttl)*6);
  box(c,p.x-2,p.y-2,4,4,GColorDarkGray);
  box(c,p.x-1,p.y-2,3,2,GColorLightGray);
 }
}
#include "moves12_view.h"
static void incoming_shot(GContext *c){
 const EnemyShot *p=&g.shot_in;
 if(!p->charge && !p->travel)return;
 static const uint8_t colors[]={0xff,0xf4,0xcb,0xcc,0xfc,0xdf,0xf5,0xe3,0xe4,
                                 0xef,0xf7,0xec,0xe9,0xd7,0xdb,0xe6,0xea,0xfb};
 static const int8_t sheet[]={-1,-1,-1,-1,6,2,10,0,-1,4,-1,8,9,3,13,7,1,12};
 GColor color=(GColor){.argb=colors[p->element]};
 if(p->charge){
  graphics_context_set_stroke_color(c,p->charge<5?RED:color);
  graphics_draw_circle(c,GPoint(cx+p->x,cy+p->y),9+p->charge/3);
  for(int i=0;i<4;i++){
   GPoint mark=radial(p->x+p->dx,p->y+p->dy,i*8,7+p->charge/3);
   box(c,mark.x-2,mark.y-2,4,4,GColorBlack);
   box(c,mark.x-1,mark.y-1,2,2,p->charge<5?RED:color);
  }
  return;
 }
 int length=shot_length(p);
 int x=shot_axis(p->x,p->dx,p->travel,length);
 int y=shot_axis(p->y,p->dy,p->travel,length);
 if(!on_screen(x,y) || blocked(x,y))return;
 int heading=attack_angle(p->dx,p->dy),age=p->travel/4;
 GPoint tail=radial(x,y,heading+16,7);
 box(c,tail.x-2,tail.y-2,4,4,color);
 if(sheet[p->element]>=0)sheet_fx(c,sheet[p->element],age,x,y,heading,1);
 else if(p->element==E_FIRE || p->element==E_WATER || p->element==E_GRASS){
  int kind=p->element==E_FIRE?0:p->element==E_GRASS?1:2;
  paint(c,impact_art[kind][age%3],x,y,1);
 }else{
  graphics_context_set_fill_color(c,color);
  graphics_fill_circle(c,GPoint(cx+x,cy+y),3+age%2);
  box(c,x-1,y-1,2,2,GColorWhite);
 }
 graphics_context_set_stroke_color(c,RED);
 graphics_draw_circle(c,GPoint(cx+x,cy+y),7);
}
static void draw_special(GContext *c){
 const Special *s=&g.special;
 if(!s->ttl)return;
 if(s->selected>=VENOSHOCK){draw_pack(c);return;}
 if(s->selected==HEAT_WAVE){
  int t=8-s->ttl;
  for(int i=0;i<12;i++){
   int a=i*32/12+t;
   GPoint p=radial(s->x[0],s->y[0],a,t*HEAT_RANGE/7);
   GPoint q=radial(s->x[0],s->y[0],a,(t-1)*HEAT_RANGE/7);
   fx_line(c,q.x,q.y,p.x,p.y,RED);
   paint(c,impact_art[0][(t+i)%3],p.x,p.y,1);
  }
 }else if(s->selected==LEAF_STORM){
  for(int i=0;i<4;i++){
   int a=i*8+2*(15-s->ttl);
   for(int j=3;j>0;j--){
    GPoint q=radial(g.x,g.y,a-j,LEAF_RANGE-6);
    box(c,q.x,q.y,5-j,5-j,GColorInchworm);
   }
   GPoint p=radial(g.x,g.y,a,LEAF_RANGE-6);
   paint(c,impact_art[1][(s->ttl+i)%3],p.x,p.y,1);
  }
 }else if(s->selected==HYDRO_PUMP){
  int dx=s->x[1]-s->x[0],dy=s->y[1]-s->y[0];
  int w=s->ttl<3?s->ttl*2:8;
  for(int i=-w;i<=w;i++){
   int x=s->x[0]-dy*i/270,y=s->y[0]+dx*i/270;
   GColor ink=abs(i)==w?GColorElectricBlue:abs(i)<2?GColorWhite:GColorVividCerulean;
   fx_line(c,x,y,x+dx,y+dy,ink);
  }
  for(int k=0;k<10;k++){
   int t=k*26+((7-s->ttl)*9)%26,j=k%2?10:-10;
   paint(c,impact_art[2][(k+s->ttl)%3],s->x[0]+(dx*t-dy*j)/270,s->y[0]+(dy*t+dx*j)/270,1);
  }
 }else{
  for(int i=1;i<=s->links;i++){
   for(int j=-1;j<=1;j++)
    spark(c,s->x[i-1]+j,s->y[i-1],s->x[i],s->y[i]+j,s->ttl+i+j);
   paint(c,impact_art[3][(i+s->ttl)%3],s->x[i],s->y[i],1);
  }
 }
}
#endif
static void draw_effects(GContext *c){
 Effect vine=g.bursts[VINE],water=g.bursts[BUBBLE],electric=g.bursts[AURA];
#ifdef PBL_PLATFORM_EMERY
 draw_special(c);
 if(water.ttl)bubble_ring(c,water);
 if(electric.ttl)discharge(c,electric);
 if(vine.ttl)vines(c,vine);
 rock_slide(c);
 for(int i=0;i<12;i++)if(g.bolts[i].ttl)projectile(c,&g.bolts[i]);
 static const uint8_t hit_art[HEALTH]={0,1,2,3,2,3,4};
 for(int i=0;i<8;i++){
  Effect e=g.impacts[i];
  if(!e.ttl)continue;
  if(e.kind>=HEALTH){
   int id=e.kind-HEALTH;
   sheet_fx(c,id==CIRCLE_THROW?11:move_sheet[id-VENOSHOCK],4-e.ttl,e.x,e.y-4,8,1);
  }else paint(c,impact_art[hit_art[e.kind]][4-e.ttl],e.x+2,e.y-4,1);
 }
#else
 for(int i=0;i<12;i++)if(g.bolts[i].ttl){
  Bolt *b=&g.bolts[i];
  if(b->kind==EMBER)box(c,b->x-2,b->y-2,5,5,RED);
  else if(b->kind==WATER)fx_line(c,b->x-b->dx,b->y-b->dy,b->x,b->y,MINT);
  else{
   box(c,b->x-3,b->y,7,1,GOLD);box(c,b->x,b->y-3,1,7,GOLD);
  }
 }
 if(vine.ttl)fx_line(c,g.x,g.y,vine.x,vine.y,MINT);
 for(int i=0;i<32;i+=4){
  int dx=ring[i],dy=ring[(i+8)%32];
  if(water.ttl){
   graphics_context_set_stroke_color(c,MINT);
   graphics_draw_circle(c,GPoint(cx+water.x+dx*(6-water.ttl)/4,cy+water.y+dy*(6-water.ttl)/4),3);
  }
  if(electric.ttl)fx_line(c,electric.x+dx/4,electric.y+dy/4,electric.x+3*dx/4,electric.y+3*dy/4,GOLD);
 }
 if(g.meteor)box(c,g.mx-4,g.my-8*(g.meteor-1)-4,8,8,GColorWhite);
#endif
 graphics_context_set_stroke_color(c,GOLD);
}
