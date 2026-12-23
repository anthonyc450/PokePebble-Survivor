#pragma once
// Time 2 simulation of the moves12 pack. All positions use current-panel pixels.
static int attack_angle(int dx,int dy){
 int angle=0,best=-1;
 for(int i=0;i<32;i++){
  int dot=dx*ring[i]-dy*ring[(i+8)&31];
  if(dot>best){angle=i;best=dot;}
 }
 return angle;
}
static bool live_target(int i){
 return vulnerable(i) && on_screen(g.m[i].x,g.m[i].y);
}
static void pack_hit(int i,int damage){
 if(live_target(i))strike(i,damage,HEALTH+g.special.selected);
}
static void pack_area(int x,int y,int r,int damage){
 for(int i=0;i<COUNT;i++)if(live_target(i) && range2(g.m[i].x-x,g.m[i].y-y)<=r*r)
  pack_hit(i,damage);
}
static bool push_enemy(int i,int dx,int dy){
 Mob *m=&g.m[i];
 int len=abs(dx)>abs(dy)?abs(dx):abs(dy);
 int x=m->x,y=m->y;
 for(int k=1;k<=len;k++){
  int u=x+dx*k/len,v=y+dy*k/len;
  if(abs(u)>95 || abs(v)>85 || blocked(u,v))break;
  m->x=u;m->y=v;
 }
 waypoint[i]=entry_cell(m);
 face_step(i,x,y);
 return m->x==x+dx && m->y==y+dy;
}
static void take_damage(int loss){
 Special *s=&g.special;
 if(s->ttl && s->selected==METAL_BURST && s->ttl>6)s->bonus+=loss;
 g.hp-=loss;
}
static bool special_holds(int i){
 Special *s=&g.special;
 if(!s->ttl)return false;
 if(s->selected==CHARM || (s->selected==CIRCLE_THROW && s->ttl>4))
  return (s->mask&(1u<<i))!=0;
 if(s->selected==AVALANCHE){
  for(int k=1;k<=s->links;k++){
   if(s->contacts[k-1]>=3 || range2(g.m[i].x-s->x[k],g.m[i].y-s->y[k])>14*14)continue;
   if(!(s->mask&(1u<<i))){
    s->mask|=1u<<i;s->contacts[k-1]++;
    pack_hit(i,special_power(AVALANCHE));
   }
   return !i?s->ttl>20:true;
  }
 }
 return false;
}
static int weakest_target(void){
 int best=-1,ratio=101;
 for(int i=0;i<COUNT;i++)if(live_target(i)){
  int pct=g.max_enemy[i]?100*g.m[i].hp/g.max_enemy[i]:100;
  if(pct<ratio){best=i;ratio=pct;}
 }
 return best;
}
static void advance_pack_move(void);
static void start_pack_move(int target,int dx,int dy){
 Special *s=&g.special;
 int id=s->selected,dmg=special_power(id);
 s->angle=attack_angle(dx,dy);
 s->dx=ring[s->angle];s->dy=-ring[(s->angle+8)&31];
 s->x[1]=g.m[target].x;s->y[1]=g.m[target].y;
 switch(id){
  case VENOSHOCK:
   pack_area(s->x[1],s->y[1],34,dmg);break;
  case METAL_BURST:break;
  case AVALANCHE:
   for(int j=-2;j<=2;j++){
    int a=(s->angle+j*3+32)&31;
    int x=g.x+ring[a]*32/44,y=g.y-ring[(a+8)&31]*32/44;
    if(!on_screen(x,y)||blocked(x,y))continue;
    int k=++s->links;s->x[k]=x;s->y[k]=y;
   }
   if(!s->links){s->links=1;s->x[1]=g.x;s->y[1]=g.y;}
   break;
  case PHANTOM_FORCE:
   // Land beyond the target only when the destination is traversable.
   for(int k=8;k>=0;k--){
    int x=g.x+(dx+s->dx/2)*k/8,y=g.y+(dy+s->dy/2)*k/8;
    if(abs(x)>89 || abs(y)>77 || blocked(x,y))continue;
    s->x[1]=x;s->y[1]=y;break;
   }
   if(g.guard<8)g.guard=8;
   break;
  case ELECTROWEB:case CHARM:{
   unsigned chosen=0;
   int limit=id==CHARM?3:6;
   for(int j=0;j<limit;j++){
    int i=special_target(g.x,g.y,270,chosen|(id==CHARM?1u:0u));
    if(i<0)break;
    chosen|=1u<<i;
    if(id==ELECTROWEB)pack_hit(i,dmg);
    if(g.m[i].hp)s->mask|=1u<<i;
   }
   break;
  }
  case KNOCK_OFF:
   for(int j=0;j<4;j++){
    int i=weakest_target();if(i<0)break;
    if(!j)face_cast(HEALTH+id,g.m[i].x-g.x,g.m[i].y-g.y);
    int mult=g.m[i].hp*10<g.max_enemy[i]*3?(i?4:3):2;
    s->x[++s->links]=g.m[i].x;s->y[s->links]=g.m[i].y;
    pack_hit(i,dmg*mult/2);if(g.m[i].hp)break;
   }
   break;
  case ATTACK_ORDER:
   for(int k=1;k<=6;k++){
    s->x[k]=g.x+ring[k*5]/4;s->y[k]=g.y-ring[(k*5+8)&31]/4;
   }
   break;
  case ROLLOUT:s->x[1]=g.x;s->y[1]=g.y;break;
  case CIRCLE_THROW:
   s->mask=1u<<target;s->links=target;
   break;
  case SCALE_SHOT:
   s->links=255;
   for(int k=1;k<=8;k++){s->x[k]=g.x;s->y[k]=g.y;}
   break;
 }
}
static void advance_pack_move(void){
 Special *s=&g.special;
 int id=s->selected,dmg=special_power(id),age=special_life[id]-s->ttl;
 switch(id){
  case VENOSHOCK:
   if(age==6)pack_area(s->x[1],s->y[1],34,(dmg+1)/2);
   break;
  case METAL_BURST:
   if(age==30)pack_area(g.x,g.y,80,dmg+3*s->bonus/2);
   break;
  case AVALANCHE:
   if(!s->ttl)for(int k=1;k<=s->links;k++)if(s->contacts[k-1]<3)
    pack_area(s->x[k],s->y[k],16,(dmg+1)/2);
   break;
  case PHANTOM_FORCE:
   if(age==5){
    // Cycle Biomes may have replaced the terrain during the fade.
    if(!blocked(s->x[1],s->y[1])){
     g.x=s->x[1];g.y=s->y[1];goal=-1;routes();
    }
    int i=special_target(g.x,g.y,43,0);
    if(i>=0)face_cast(HEALTH+id,g.m[i].x-g.x,g.m[i].y-g.y);
    pack_area(g.x,g.y,43,dmg);
   }
   break;
  case TAILWIND:
   if(age%5==0)for(int i=0;i<COUNT;i++)if(live_target(i)){
    int x=g.m[i].x-s->x[0],y=g.m[i].y-s->y[0],u=x*s->dx+y*s->dy;
    if(u<0 || u>150*44 || abs(x*s->dy-y*s->dx)>22*44)continue;
    pack_hit(i,dmg);
    if(i && g.m[i].hp)push_enemy(i,s->dx/5,s->dy/5);
   }
   break;
  case ATTACK_ORDER:
   for(int k=1;k<=6;k++){
    int i=special_target(s->x[k],s->y[k],270,0);if(i<0)break;
    int dx=g.m[i].x-s->x[k],dy=g.m[i].y-s->y[k],len=abs(dx)+abs(dy);
    if(len>12){s->x[k]+=dx*12/len;s->y[k]+=dy*12/len;}
    else if(k==age%6+1)pack_hit(i,dmg);
   }
   break;
  case ROLLOUT:{
   int x=s->x[1]+s->dx/4,y=s->y[1]+s->dy/4;
   if(!on_screen(x,y)||blocked(x,y)){s->ttl=0;break;}
   s->x[1]=x;s->y[1]=y;
   for(int i=0;i<COUNT;i++)if(live_target(i) && !(s->mask&(1u<<i))){
    int r=15+minval(8,s->hits*2);
    if(range2(g.m[i].x-x,g.m[i].y-y)>r*r)continue;
    s->mask|=1u<<i;pack_hit(i,dmg+minval(10,s->hits*2));s->hits++;
   }
   break;
  }
  case CIRCLE_THROW:{
   if(s->ttl<4)break;
   int i=s->links;
   if(!s->mask || !push_enemy(i,s->dx/5,s->dy/5))s->ttl=4;
   s->x[1]=g.m[i].x;s->y[1]=g.m[i].y;
   if(s->ttl==4)pack_area(s->x[1],s->y[1],28,dmg);
   break;
  }
  case CHARM:
   if(age%6==0)for(int i=1;i<COUNT;i++)if(s->mask&(1u<<i)){
    int j=special_target(g.m[i].x,g.m[i].y,96,s->mask);
    if(j>=0){
     face_attack(i,g.m[j].x-g.m[i].x,g.m[j].y-g.m[i].y);
     pack_hit(j,dmg);
    }
   }
   break;
  case SCALE_SHOT:
   for(int k=0;k<8;k++)if(s->links&(1u<<k)){
    int a=(s->angle+4*k+age/5)&31;
    int x=s->x[k+1]+=ring[a]/3,y=s->y[k+1]-=ring[(a+8)&31]/3;
    if(!on_screen(x,y)||blocked(x,y)){s->links&=~(1u<<k);continue;}
    int i=special_target(x,y,12,s->mask);
    if(i<0)continue;
    s->links&=~(1u<<k);s->mask|=1u<<i;
    pack_hit(i,dmg);
    g.guard=minval(24,g.guard+4);
   }
   break;
 }
}
