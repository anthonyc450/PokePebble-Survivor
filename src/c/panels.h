#pragma once
// The camera moves by exactly one field. Entity coordinates are relative to it.
static bool on_screen(int x,int y){return x>=-100 && x<100 && y>=-90 && y<90;}
static int entry_cell(Mob *m){
 return cell(clamp_axis(m->x,95),clamp_axis(m->y,85));
}
static bool cross_panel(int dx,int dy){
 Block next[7];
 int sx=dx*200,sy=dy*180;
 int x=g.x+dx-sx,y=g.y+dy-sy;
 layout_at(next,world.map,world.col+dx,world.row+dy);
 if(solid(next,x,y))return false;
 world.col+=dx;world.row+=dy;world.slide=13;
 // Only the orbit follows its caster to a new panel.
 if(g.special.selected!=LEAF_STORM)g.special.ttl=0;
 g.shot_in=(EnemyShot){.wait=20};
 world.altar=world.hold=0;
 memcpy(terrain,next,sizeof next);goal=-1;g.x=x;g.y=y;
 for(int i=0;i<COUNT;i++)if(g.m[i].hp){
  Mob *m=&g.m[i];m->x-=sx;m->y-=sy;
  if(on_screen(m->x,m->y))waypoint[i]=entry_cell(m);
 }
 for(int i=0;i<DROPS;i++)if(g.gems[i].hp){
  g.gems[i].x-=sx;g.gems[i].y-=sy;
 }
 for(int i=0;i<12;i++)if(g.bolts[i].ttl){g.bolts[i].x-=sx;g.bolts[i].y-=sy;}
 if(g.meteor){g.mx-=sx;g.my-=sy;}
 if(g.warning || world.cast.flash){g.hazard_x-=sx;g.hazard_y-=sy;}
 for(int i=0;i<HEALTH+8;i++){
  Effect *e=i<HEALTH?&g.bursts[i]:&g.impacts[i-HEALTH];
  if(e->ttl){
   if(on_screen(e->x-sx,e->y-sy)){e->x-=sx;e->y-=sy;}
   else e->ttl=0;
  }
 }
 return true;
}
// Enemies in a previous panel route to its exit, then rejoin the local pursuit
// field. Two cached fields cover straight runs and turns without per-enemy maps.
typedef struct {int map,x,y,dx,dy;unsigned char cost[CELLS];} ExitRoute;
static ExitRoute exits[2];
static int exit_cursor;
static int panel_axis(int n,int span){return n>=0?(n+span/2)/span:-((-n+span/2-1)/span);}
static bool chase_panel(Mob *m){
 if(!panels_open() || on_screen(m->x,m->y))return false;
 int col=panel_axis(m->x,200),row=panel_axis(m->y,180);
 int x=m->x-200*col,y=m->y-180*row;
 int dx=col?(col>0?-1:1):0,dy=col?0:(row>0?-1:1);
 int ax=world.col+col,ay=world.row+row;
 ExitRoute *route=NULL;
 for(int i=0;i<2;i++){
  ExitRoute *p=&exits[i];
  if(p->x==ax && p->y==ay && p->map==world.map && p->dx==dx && p->dy==dy)route=p;
 }
 if(!route){
  Block layout[7];layout_at(layout,world.map,ax,ay);
  route=&exits[exit_cursor++%2];
  route->map=world.map;route->x=ax;route->y=ay;route->dx=dx;route->dy=dy;
  flow(route->cost,layout,100*dx,90*dy,100,90);
 }
 int n=cell(x,y),next=n;
 for(int k=0;k<4;k++){
  int a=n+offsets[k];
  if(a>=0 && a<CELLS && abs(px(n)-px(a))<=5 && route->cost[a]<route->cost[next])next=a;
 }
 int u=px(next),v=py(next);
 if(route->cost[n]==0){u+=dx*5;v+=dy*5;}
 if(route->cost[n]>=254){
  // A biome transition can put a distant enemy inside a new obstacle.
  int best=99999;
  for(int j=0;j<CELLS;j++)if(route->cost[j]<254){
   int d=abs(px(j)-x)+abs(py(j)-y);
   if(d<best){best=d;u=px(j);v=py(j);}
  }
  m->x+=u-x;m->y+=v-y;
 }else{
  m->x+=(u>x)-(u<x);m->y+=(v>y)-(v<y);
 }
 if(on_screen(m->x,m->y)){
  // The old panel routes toward the doorway. If the new shore is
  // solid, stay one pixel outside and keep following the exit field.
  if(blocked(m->x,m->y)){
   if(dx)m->x=dx>0?-101:100;
   else m->y=dy>0?-91:90;
  }else waypoint[m-g.m]=entry_cell(m);
 }
 return true;
}
