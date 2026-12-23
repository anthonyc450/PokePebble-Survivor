#define main checks_main
#include "million_checks.c"
#undef main
static int stuck,clips,flips,recycled,hit_new,visible;
static void prove(int id,int verbose){
 unsigned seed=0x8ad71051u+id*2654435761u;
 state=seed;srand(seed);errors=variant=expected=observed=0;
 partner=n(25);region=n(13);hard=n(4);type=n(18);
 memset(waypoint,0,sizeof waypoint);memset(exits,0,sizeof exits);exit_cursor=0;
 if(id/90000==3){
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
 int t=0,entered=0,first=0;
  if(verbose) printf("Case %d map %d to %d,%d hero %d,%d mob %d,%d water %d,%d footprint %d,%d\n",id,world.map,world.col,world.row,g.x,g.y,g.m[1].x,g.m[1].y,terrain[6].x,terrain[6].y,terrain[6].w,terrain[6].h);
 while(t++<600 && distance_to(&g.m[1])>121){
  chase(&g.m[1]);
  if(!entered && on_screen(g.m[1].x,g.m[1].y)){
   entered=1;first=t;
   if(blocked(g.m[1].x,g.m[1].y))clips++;
  }
  if(verbose && entered && t<first+3)printf("Step %d x %d y %d blocked %d\n",t,g.m[1].x,g.m[1].y,blocked(g.m[1].x,g.m[1].y));
 }
 if(distance_to(&g.m[1])>121)expect(distance_to(&g.m[1]),121,16);
 expect(g.m[1].hp,30,32);

  if(distance_to(&g.m[1])>121)stuck++;
  if(verbose)printf("Last step %d x %d y %d distance^2 %d\n",t-1,g.m[1].x,g.m[1].y,distance_to(&g.m[1]));
 }else{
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
 if(verbose)printf("Case %d shot kind %d x %d y %d original HP %d, after combat %d, bullet TTL %d\n",id,kind,x,y,hp,g.m[1].hp,g.bolts[0].ttl);
  g.ticks++;routes();tide();
  if(g.m[1].hp)recycled++;
  int health=g.m[1].hp;
  if(verbose)printf("Slot 1 new x %d y %d HP %d\n",g.m[1].x,g.m[1].y,g.m[1].hp);
  // Follow only the original shot. Suppress further casts to attribute damage.
  g.used=0;
 expect(g.m[1].hp>0,variant==0,2);
 combat();
 // A projectile should expire with its target, even when the slot is recycled.
 if(g.bolts[0].ttl)flips++;
  for(int step=0;step<11 && g.bolts[0].ttl;step++)combat();
  if(g.m[1].hp<health)hit_new++;
  if(verbose)printf("New HP after projectile %d\n",g.m[1].hp);

 }
}
int main(void){
 for(int i=270000;i<360000;i++)prove(i,i==270140);
 for(int i=540000;i<630000;i++)prove(i,i==540032);
 printf("clips %d stuck %d recycled %d retargeted %d hit_new %d\n",clips,stuck,recycled,flips,hit_new);
 return 0;
}
