#pragma once
#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>

#define COUNT 24
#define DROPS 32
#ifdef PBL_PLATFORM_EMERY
#define WAVE_TICKS 350
#else
#define WAVE_TICKS 300
#endif
#define WAVES 6
#define SLOTS 4
#define MAX_RANK 5
typedef struct { int x,y,hp; } Mob;
typedef enum { PICK, RUN, BOOST, PAUSE, LOST, WON, LAB, MOVES, SETUP, SPECIAL } Mode;
enum { EMBER,VINE,WATER,SHOCK,BUBBLE,AURA,ROCK,HEALTH,POWER,HASTE,MAGNET,BOON_BASE };
typedef struct { int16_t x,y; int8_t target,kind,power,ttl,dx,dy; } Bolt;
typedef struct { int16_t x,y; int8_t kind,ttl; } Effect;
#ifdef PBL_PLATFORM_EMERY
enum { HEAT_WAVE,LEAF_STORM,HYDRO_PUMP,THUNDERBOLT,
 VENOSHOCK,METAL_BURST,AVALANCHE,PHANTOM_FORCE,TAILWIND,ELECTROWEB,
 KNOCK_OFF,ATTACK_ORDER,ROLLOUT,CIRCLE_THROW,CHARM,SCALE_SHOT,SPECIAL_COUNT };
enum { RECHARGE=120,HEAT_RANGE=96,LEAF_RANGE=60,CHAIN_RANGE=80 };
typedef struct {
 int16_t x,y,dx,dy;
 uint8_t source,element,charge,travel,wait;
} EnemyShot;
typedef struct {
 uint8_t selected,cool,ttl,miss,links,locked_hint;
 int16_t x[9],y[9];
 int16_t dx,dy;
 unsigned mask;
 uint8_t angle,hits,bonus,contacts[5];
} Special;
#else
enum { SPECIAL_COUNT=0 };
#endif
enum { CARDS=BOON_BASE+SPECIAL_COUNT };
typedef struct {
 Mode mode;
 bool landed,finale;
 int hero,choice,x,y,hp,maxhp,facing,moving,flash,guard,shot;
 int ticks,kills,xp,level,wave,coins,boss_hp,spawn_in;
 int offers[3],offer_count,slots[SLOTS],used;
 uint8_t rank[CARDS],cool[HEALTH],kind[COUNT];
 int meteor,mx,my,cast_dir,cast_move;
 Effect bursts[HEALTH],impacts[8];
 unsigned next_impact;
 int warning,hazard_x,hazard_y;
 Mob m[COUNT],gems[DROPS];
 Bolt bolts[12];
#ifdef PBL_PLATFORM_EMERY
 Special special;
 EnemyShot shot_in;
 uint8_t level_wait;
 int max_enemy[COUNT];
#endif
} Game;
static Game g;
static int wallet,training[4];
static const int ring[]={0,8,16,23,30,36,40,43,44,43,40,36,30,23,16,8,
 0,-8,-16,-23,-30,-36,-40,-43,-44,-43,-40,-36,-30,-23,-16,-8};
#include "arena.h"
#ifdef PBL_PLATFORM_EMERY
#include "world.h"
#else
#define roll(n) (rand()%(n))
#endif

static int range2(int x,int y){
 // Multi-panel runs can put old drops well beyond attack range.
 if(x>30000 || x< -30000 || y>30000 || y< -30000)return 2000000000;
 return x*x+y*y;
}
static int distance_to(Mob *m){return range2(m->x-g.x,m->y-g.y);}
static int xp_needed(void){
#ifdef PBL_PLATFORM_EMERY
 if(world.mode==RIFT || world.mode==JUDGMENT)return 3+g.level*2;
 int late=g.level>12?g.level-12:0;
 int curve=5+g.level*2+late*(late+2)/10;
 return curve+(world.mode==QUICK?g.level/3:0);
#else
 return 3+g.level*2;
#endif
}
static int price(int hero){return 15*(training[hero]+1);}
static bool train(int hero){
 if(training[hero]>=5 || wallet<price(hero))return false;
 wallet-=price(hero);
 training[hero]++;
 return true;
}
static void start(int hero){
 static const int hp[]={10,13,12,9};
 g=(Game){.mode=RUN,.hero=hero,.level=1,.wave=1,.used=1};
 g.hp=g.maxhp=hp[hero]+training[hero];
 g.slots[0]=hero;
 g.rank[hero]=1;
 goal=-1;
#ifdef PBL_PLATFORM_EMERY
 g.special.selected=SPECIAL_COUNT;
 reset_world();
#endif
}
static void draft(void){
 int pool[BOON_BASE],n=0;
 for(int i=0;i<BOON_BASE;i++){
  if(i<HEALTH && !g.rank[i] && g.used==SLOTS)continue;
  if(g.rank[i]<MAX_RANK)pool[n++]=i;
 }
 g.offer_count=0;
#ifdef PBL_PLATFORM_EMERY
 // Give each starter a different rotation. The second offer is always new.
 static const uint8_t order[]={HEAT_WAVE,VENOSHOCK,AVALANCHE,ATTACK_ORDER,
  LEAF_STORM,PHANTOM_FORCE,CHARM,ELECTROWEB,HYDRO_PUMP,ROLLOUT,CIRCLE_THROW,
  TAILWIND,THUNDERBOLT,SCALE_SHOT,KNOCK_OFF,METAL_BURST};
 int boons[SPECIAL_COUNT],count=0;
 for(int i=0;i<SPECIAL_COUNT;i++){
  int id=BOON_BASE+order[(4*g.hero+g.level-2+i+SPECIAL_COUNT)%SPECIAL_COUNT];
  // Standalone rifts never spawn an enemy these moves can affect.
  if(world.mode==RIFT && (id==BOON_BASE+CHARM || id==BOON_BASE+CIRCLE_THROW))continue;
  if(g.rank[id]<MAX_RANK)boons[count++]=id;
 }
 int regular=count?2:3;
#else
 int regular=3;
#endif
 // Guarantee one move card while there is a move left to learn or improve.
 int moves=0;
 while(moves<n && pool[moves]<HEALTH)moves++;
 for(int j=0;j<regular && n;j++){
  int k=roll((!j && moves)?moves:n);
  g.offers[g.offer_count++]=pool[k];
  pool[k]=pool[--n];
 }
#ifdef PBL_PLATFORM_EMERY
 for(int j=0;j<count && g.offer_count<3;j++)g.offers[g.offer_count++]=boons[j];
#endif
 if(!g.offer_count)return;
 g.choice=0;
 g.mode=BOOST;
}
static void choose(int index){
 if(g.mode!=BOOST || index<0 || index>=g.offer_count)return;
 int id=g.offers[index];
 if(id<HEALTH && !g.rank[id])g.slots[g.used++]=id;
 g.rank[id]++;
#ifdef PBL_PLATFORM_EMERY
 if(id>=BOON_BASE){
  if(g.special.selected==SPECIAL_COUNT)g.special.selected=id-BOON_BASE;
  g.special.locked_hint=0;
 }
#endif
 if(id==HEALTH){
  g.maxhp+=2;g.hp+=5;
  if(g.hp>g.maxhp)g.hp=g.maxhp;
 }
 g.mode=RUN;
}
static void drop_at(Mob *m,int value){
 int slot=0;
 for(int k=0;k<DROPS;k++){
  if(!g.gems[k].hp){slot=k;break;}
  if(g.gems[k].hp<g.gems[slot].hp)slot=k;
 }
 // Combine drops when the field fills up instead of losing XP.
 g.gems[slot]=(Mob){m->x,m->y,g.gems[slot].hp+value};
}
static bool vulnerable(int index){
#ifdef PBL_PLATFORM_EMERY
 if(!index && world.judgment)return false;
#endif
 return g.m[index].hp>0;
}
static void apply_damage(int index,int power){
 Mob *m=&g.m[index];
 if(!vulnerable(index))return;
 g.landed=true;
 int dealt=power;
#ifdef PBL_PLATFORM_EMERY
 if(world.mode==MEGA)dealt=(dealt*(g.ticks<1800?108:120)+50)/100;
#endif
 m->hp-=dealt;
#ifdef PBL_PLATFORM_EMERY
 // A boss-only fight grants one choice at each quarter of health lost.
 if(!index && world.mode==RIFT && g.level<=3 && m->hp>0 &&
    4*m->hp<=(4-g.level)*g.boss_hp && g.xp<xp_needed())g.xp=xp_needed();
#endif
 if(m->hp>0)return;
 m->hp=0;
 if(!index)g.warning=0;
#ifdef PBL_PLATFORM_EMERY
 if(g.shot_in.charge && g.shot_in.source==index)g.shot_in.charge=0;
 g.special.mask&=~(1u<<index);
#endif
 g.kills++;
#ifdef PBL_PLATFORM_EMERY
 reward(index?1:20);
#else
 g.coins+=index?1:20;
#endif
 drop_at(m,index?2:12);
 if(!index && g.finale)g.mode=WON;
}
static void hit(int index,int power){
 int dealt=power+g.rank[POWER];
#ifdef PBL_PLATFORM_EMERY
 Special *s=&g.special;
 if(s->ttl && s->selected==ELECTROWEB && (s->mask&(1u<<index)) && g.m[index].hp){
  for(int i=0;i<COUNT;i++)if(i!=index && (s->mask&(1u<<i)))
   apply_damage(i,(dealt+3)/4);
 }
#endif
 apply_damage(index,dealt);
}
static int nearest(int x,int y,int limit){
 int found=-1;
 for(int i=0;i<COUNT;i++){
  Mob *m=&g.m[i];
  if(!vulnerable(i))continue;
#ifdef PBL_PLATFORM_EMERY
  if(panels_open() && !on_screen(m->x,m->y))continue;
#endif
  int d=range2(m->x-x,m->y-y);
  if(d<=limit){found=i;limit=d;}
 }
 return found;
}
static void strike(int index,int power,int kind){
 Mob *m=&g.m[index];
 if(!vulnerable(index))return;
#ifdef PBL_PLATFORM_EMERY
 if(panels_open() && !on_screen(m->x,m->y))return;
#endif
 g.impacts[g.next_impact++%8]=(Effect){m->x,m->y,kind,4};
 hit(index,power);
}
#ifdef PBL_PLATFORM_EMERY
#include "special.h"
#endif
static void area(int x,int y,int radius,int power,int kind){
 for(int i=0;i<COUNT;i++){
  Mob *m=&g.m[i];
  if(m->hp && range2(x-m->x,y-m->y)<=radius*radius)strike(i,power,kind);
 }
}
static int damage_at_rank(int id,int rank){
 static const int strength[]={4,5,3,2,3,2,6};
 return strength[id]+(rank-1)*3/2;
}
static int move_damage(int id){return damage_at_rank(id,g.rank[id]);}
static int cooldown_at_rank(int id,int rank){
 // Tenths of a second. Haste and move mastery stack up to 35%.
#ifdef PBL_PLATFORM_EMERY
 static const int interval[]={9,9,8,6,30,22,25};
#else
 static const int interval[]={8,8,7,5,28,20,23};
#endif
 return (interval[id]*(100-5*g.rank[HASTE]-(rank>=3?10:0))+50)/100;
}
static int cooldown(int id){return cooldown_at_rank(id,g.rank[id]);}
static void cast(int id){
 int rank=g.rank[id],power=move_damage(id);
 int radius=id==VINE?48:id==BUBBLE?55:id==AURA?33:100;
 int target=nearest(g.x,g.y,radius*radius);
 if(target<0)return;
 Mob *m=&g.m[target];
 int dx=m->x-g.x,dy=m->y-g.y;
 g.cast_move=id;
 g.cast_dir=abs(dx)>abs(dy)?(dx<0?1:3):(dy<0?2:0);
 if(id==VINE){
  g.bursts[id]=(Effect){m->x,m->y,id,4};
  area(m->x,m->y,18+rank*2,power,id);
 }else if(id==BUBBLE || id==AURA){
  g.bursts[id]=(Effect){g.x,g.y,id,5};
  area(g.x,g.y,radius,power,id);
 }else if(id==ROCK){
  g.mx=m->x;g.my=m->y;g.meteor=5;
 }else{
  for(int i=0;i<12;i++)if(!g.bolts[i].ttl){
   g.bolts[i]=(Bolt){g.x,g.y,target,id,power,12,0,0};
   break;
  }
 }
 g.shot=2;
 g.cool[id]=cooldown(id);
}
static void combat(void){
 for(int i=0;i<HEALTH;i++)if(g.bursts[i].ttl)g.bursts[i].ttl--;
 for(int i=0;i<8;i++)if(g.impacts[i].ttl)g.impacts[i].ttl--;
 if(g.meteor && --g.meteor==1){
  g.bursts[ROCK]=(Effect){g.mx,g.my,ROCK,4};
  area(g.mx,g.my,26,move_damage(ROCK),ROCK);
 }
 for(int i=0;i<12;i++){
  Bolt *b=&g.bolts[i];
  if(!b->ttl)continue;
  Mob *target=&g.m[b->target];
  if(!vulnerable(b->target)){b->ttl=0;continue;}
#ifdef PBL_PLATFORM_EMERY
  if(panels_open() && !on_screen(target->x,target->y)){b->ttl=0;continue;}
#endif
  int dx=target->x-b->x,dy=target->y-b->y;
  int length=abs(dx)>abs(dy)?abs(dx):abs(dy);
  if(length<=11){
   strike(b->target,b->power,b->kind);b->ttl=0;
  }else{
   b->dx=11*dx/length;b->dy=11*dy/length;
   b->x+=b->dx;b->y+=b->dy;b->ttl--;
  }
 }
 for(int i=0;i<g.used;i++){
  int id=g.slots[i];
  if(g.cool[id])g.cool[id]--;
  if(!g.cool[id])cast(id);
 }
}
static void spawn(int slot,int direction){
 for(int k=0;k<32;k++){
  int a=(direction+k)%32;
  int n=cell(ring[a]*SPAWN/44,-ring[(a+8)%32]*SPAWN/44);
  int x=px(n),y=py(n);
  if(dist[n]>=254 || range2(g.x-x,g.y-y)<36*36)continue;
  int tier=g.wave;
#ifdef PBL_PLATFORM_EMERY
  tier=world.mode==ENDLESS?minval(6,difficulty_tier()):world.mode==CAVE?minval(6,cave_floor()):clamp_wave();
#endif
  int hp=3+2*(tier-1)+(tier>=4?tier-2:0);
  g.kind[slot]=slot?(roll(3)?3:5):4;
  if(!slot)hp=g.boss_hp=g.finale?360:110;
#ifdef PBL_PLATFORM_EMERY
  if(!slot && world.mode==QUICK)hp=g.finale?420:g.wave==2?48:150;
  if(slot){
   if(g.kind[slot]==5)hp+=2+tier/4;
   if(world.mode!=QUICK && world.mode!=CAVE && !world.judgment && !world.rift){
    int late=world.elapsed>4500?world.elapsed-4500:0;
    int pace=world.mode==MEGA?1200:world.mode==ENDLESS?1000:480;
    hp+=minval(40,late/pace);
   }
  }
  hp=enemy_health(hp);
  if(!slot){g.boss_hp=hp;reset_boss();}
#endif
  g.m[slot]=(Mob){x,y,hp};
#ifdef PBL_PLATFORM_EMERY
  g.max_enemy[slot]=hp;
#endif
  return;
 }
}
#ifdef PBL_PLATFORM_EMERY
#include "modes.h"
#include "ranged.h"
#endif
static void tide(void){
#ifdef PBL_PLATFORM_EMERY
 if(world_tick())return;
#endif
 if(g.ticks%WAVE_TICKS==0 && !g.finale){
  if(g.wave==WAVES)g.finale=true;
  else g.wave++;
  bool boss_wave=g.wave==4 || g.finale;
#ifdef PBL_PLATFORM_EMERY
  if(g.wave==2)boss_wave=true;
#endif
  if(boss_wave && (!g.m[0].hp || g.finale)){
   spawn(0,roll(32));
   g.warning=0;
  }
 }
#ifdef PBL_PLATFORM_EMERY
 if(world.mode==QUICK){
  populate(clamp_wave(),g.ticks%WAVE_TICKS>=WAVE_TICKS-70);
  return;
 }
#endif
 if(g.spawn_in>0){g.spawn_in--;return;}
 bool surge=g.ticks%WAVE_TICKS>=WAVE_TICKS-60;
 int a=roll(32);
 for(int i=1,left=surge?3:1;i<COUNT && left;i++){
  if(g.m[i].hp)continue;
  spawn(i,a);a=(a+2)%32;left--;
 }
 g.spawn_in=surge?17-g.wave:g.finale?12:11-g.wave;
}
static void collect(void){
 int reach=43+g.rank[MAGNET]*10;
 for(int i=0;i<DROPS;i++){
  Mob *d=&g.gems[i];
  if(!d->hp)continue;
  int dist2=distance_to(d);
  if(dist2<=144){g.xp+=d->hp;d->hp=0;}
  else if(dist2<reach*reach || (g.ticks%100)<18){
   d->x+=(g.x-d->x)/4;d->y+=(g.y-d->y)/4;
  }
 }
#ifdef PBL_PLATFORM_EMERY
 // Keep overflow when a magnet collects several drops together. Allow
 // movement between decisions, and freeze the wait whenever play pauses.
 if(g.level_wait && --g.level_wait)return;
#endif
 if(g.xp>=xp_needed()){
  g.xp-=xp_needed();g.level++;draft();
#ifdef PBL_PLATFORM_EMERY
  if(g.mode==BOOST && world.mode!=RIFT)g.level_wait=40;
#endif
 }
}
static void tick(int dir){
 if(g.mode!=RUN)return;
 g.landed=false;g.ticks++;
 if(g.moving)g.moving--;
 if(g.flash)g.flash--;
 if(g.guard)g.guard--;
 if(g.shot)g.shot--;
 move_hero(dir*4,0);
#ifdef PBL_PLATFORM_EMERY
 if(world.mode==MEGA && dir && g.ticks%3==0)move_hero(dir,0);
#endif
 routes();tide();
 if(g.mode!=RUN)return;
#ifdef PBL_PLATFORM_EMERY
 special_tick();
 if(g.mode!=RUN)return;
 enemy_shots();
 if(g.hp<=0){
  g.hp=0;g.mode=LOST;
  if(world.rift && world.mode!=RIFT)leave_rift(false);
  return;
 }
#endif
 // Telegraph the target before dealing damage. Menus pause both timers.
 if(!g.m[0].hp)g.warning=0;
 else if(!g.warning){
#ifdef PBL_PLATFORM_EMERY
  if(!world.rest || --world.rest==0){
   if(!boss_shot())start_warning();
  }
#else
  if(g.ticks%(g.finale?26:38)==0){
   g.hazard_x=g.x;g.hazard_y=g.y;g.warning=15;
  }
#endif
 }else if(g.warning && --g.warning==0 && !g.guard &&
           
#ifdef PBL_PLATFORM_EMERY
          in_warning()
#else
          range2(g.x-g.hazard_x,g.y-g.hazard_y)<=16*16
#endif
          ){
#ifdef PBL_PLATFORM_EMERY
  take_damage(world.judgment?(g.maxhp+3)/4:difficulty_damage(3));
#else
  g.hp-=3;
#endif
  g.guard=10;g.flash=4;
  if(g.hp<=0){g.hp=0;g.mode=LOST;
#ifdef PBL_PLATFORM_EMERY
   if(world.rift && world.mode!=RIFT)leave_rift(false);
#endif
   return;}
 }
 for(int i=0;i<COUNT;i++){
  Mob *m=&g.m[i];
  if(!m->hp)continue;
#ifdef PBL_PLATFORM_EMERY
  if(special_holds(i)){
   if(g.shot_in.charge && g.shot_in.source==i)g.shot_in.charge=0;
   continue;
  }
  bool aiming=g.shot_in.charge && g.shot_in.source==i;
  if(!aiming){
#endif
  if(i || g.ticks%2==0)chase(m);
  if(g.kind[i]==5 && !(g.ticks%3))chase(m);
#ifdef PBL_PLATFORM_EMERY
  }
#endif
  if(!g.guard && distance_to(m)<=(i?121:361)){
   int loss=i?1:3;
#ifdef PBL_PLATFORM_EMERY
   loss=difficulty_damage(loss);
   if(world.judgment && !i)loss=(g.maxhp*4+9)/10;
   take_damage(loss);
#else
   g.hp-=loss;
#endif
   g.guard=10;g.flash=4;
   if(g.hp<=0){g.hp=0;g.mode=LOST;
#ifdef PBL_PLATFORM_EMERY
   if(world.rift && world.mode!=RIFT)leave_rift(false);
#endif
   return;}
  }
 }
 combat();
 if(g.mode==RUN)collect();
}
