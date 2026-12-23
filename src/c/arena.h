#pragma once
// Coordinates also drive the renderer. Each obstacle has a solid footprint.
typedef struct { int x,y,w,h; } Block;
#ifdef PBL_PLATFORM_EMERY
#define LIMIT_X 89
#define LIMIT_Y 77
#define FIELD 89
#define GRID 41
#define SPAWN 90
static Block terrain[]={
 {-80,-72,9,12},{80,-72,9,12},{-80,72,9,12},{80,72,9,12},
 {-40,34,7,5},{40,-34,7,5},{-83,0,18,15}
};
#else
#define LIMIT_X 55
#define LIMIT_Y 51
#define FIELD 62
#define GRID 29
#define SPAWN 66
static const Block terrain[]={
 {-54,-47,9,12},{54,-47,9,12},{-54,47,9,12},{54,47,9,12},
 {-30,24,7,5},{30,-24,7,5},{-61,0,14,15}
};
#endif
static bool solid(const Block *layout,int x,int y){
 for(int i=0;i<7;i++){
  const Block *b=&layout[i];
  if(!b->w)continue;
  if(abs(x-b->x)<=b->w+6 && abs(y-b->y)<=b->h+6)return true;
 }
 return false;
}
static bool blocked(int x,int y){return solid(terrain,x,y);}
#ifdef PBL_PLATFORM_EMERY
static bool panels_open(void);
static bool cross_panel(int dx,int dy);
static bool chase_panel(Mob *m);
#endif
// Shared distance field. Four-way links prevent cutting through corners.
#define RADIUS (GRID/2*5)
#define CELLS (GRID*GRID)
static unsigned char dist[CELLS];
static unsigned short queue[CELLS];
static int goal=-1;
static int cell(int x,int y){return (x+RADIUS+2)/5+GRID*((y+RADIUS+2)/5);}
static int px(int n){return (n%GRID)*5-RADIUS;}
static int py(int n){return (n/GRID)*5-RADIUS;}
static const int offsets[]={-1,1,-GRID,GRID};
static void flow(unsigned char *dist,const Block *layout,int x0,int y0,int w,int h){
 int target=cell(x0,y0);
 int root=target,best=100000;
 for(int n=0;n<CELLS;n++){
  int x=px(n),y=py(n);
  dist[n]=(abs(x)>w||abs(y)>h||solid(layout,x,y))?255:254;
  int d=(x-x0)*(x-x0)+(y-y0)*(y-y0);
  if(dist[n]==254 && d<best){best=d;root=n;}
 }
 int count=1;
 queue[0]=root;dist[root]=0;
 for(int i=0;i<count;i++){
  int n=queue[i];
  for(int k=0;k<4;k++){
   int m=n+offsets[k];
   if(m<0||m>=CELLS||abs(px(m)-px(n))>5||dist[m]!=254)continue;
   dist[m]=dist[n]+1;queue[count++]=m;
  }
 }
}
static void routes(void){
 int target=cell(g.x,g.y);
 if(target==goal)return;
 goal=target;
#ifdef PBL_PLATFORM_EMERY
 flow(dist,terrain,g.x,g.y,panels_open()?95:RADIUS,panels_open()?85:SPAWN);
#else
 flow(dist,terrain,g.x,g.y,RADIUS,RADIUS);
#endif
}
static int waypoint[COUNT];
static void chase(Mob *m){
#ifdef PBL_PLATFORM_EMERY
 if(chase_panel(m))return;
#endif
 int *dest=&waypoint[m-g.m];
 if(m->x%5==0 && m->y%5==0){
 int n=cell(m->x,m->y),next=n;
 for(int k=0;k<4;k++){
  int a=n+offsets[k];
  if(a<0||a>=CELLS||abs(px(a)-px(n))>5||dist[a]>=dist[n])continue;
  if(next==n || abs(px(a)-g.x)+abs(py(a)-g.y)<abs(px(next)-g.x)+abs(py(next)-g.y))next=a;
 }
 *dest=next;
 }
 int dx=px(*dest)-m->x,dy=py(*dest)-m->y;
 int x=m->x+(dx>0)-(dx<0),y=m->y+(dy>0)-(dy<0);
 if(!blocked(x,y)){m->x=x;m->y=y;}

}
static int clamp_axis(int value,int limit){
 return value<-limit?-limit:value>limit?limit:value;
}
static void move_hero(int dx,int dy){
 if(g.mode!=RUN)return;
 int oldx=g.x,oldy=g.y;
 // Sweep each pixel so taps cannot skip over a thin obstacle.
 for(int i=0;i<abs(dx);i++){
  int x=g.x+(dx>0?1:-1);
#ifdef PBL_PLATFORM_EMERY
  if(panels_open()){
   if(x>=100 || x< -100){if(!cross_panel(dx>0?1:-1,0))break;continue;}
  }else
#endif
  x=clamp_axis(x,LIMIT_X);
  if(blocked(x,g.y))break;
  g.x=x;
 }
 for(int i=0;i<abs(dy);i++){
  int y=g.y+(dy>0?1:-1);
#ifdef PBL_PLATFORM_EMERY
  if(panels_open()){
   if(y>=90 || y< -90){if(!cross_panel(0,dy>0?1:-1))break;continue;}
  }else
#endif
  y=clamp_axis(y,LIMIT_Y);
  if(blocked(g.x,y))break;
  g.y=y;
 }
 if(g.x!=oldx || g.y!=oldy){
  // A panel crossing wraps the coordinates but keeps the input direction.
  g.facing=heading(g.x!=oldx?dx:0,g.y!=oldy?dy:0,g.facing);
  g.moving=3;
 }
}
