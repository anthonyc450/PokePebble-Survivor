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
enum { FACE_DOWN,FACE_LEFT,FACE_UP,FACE_RIGHT,FACE_DR,FACE_DL,FACE_UR,FACE_UL };
typedef struct { uint8_t facing,aim,attack; } EnemyPose;
// Quantize in arena coordinates. Display rotation happens after rendering.
static int heading(int dx,int dy,int previous){
 if(!dx && !dy)return previous;
 int x=abs(dx),y=abs(dy);
 if(y*12<=x*5)return dx<0?FACE_LEFT:FACE_RIGHT;
 if(x*12<=y*5)return dy<0?FACE_UP:FACE_DOWN;
 return dy<0?(dx<0?FACE_UL:FACE_UR):(dx<0?FACE_DL:FACE_DR);
}
typedef enum { PICK, RUN, BOOST, PAUSE, LOST, WON, LAB, MOVES, SETUP, SPECIAL } Mode;
enum { EMBER,VINE,WATER,SHOCK,BUBBLE,AURA,ROCK,HEALTH,POWER,HASTE,MAGNET,BOON_BASE };
enum { PARTNERS=25,CREDITS_ITEM=PARTNERS,SETTINGS_ITEM,LAB_ITEM,PICK_ITEMS };
enum { EVOLVED_FORMS=PARTNERS*2-1,EVOLUTION_FRAMES=34,SWAP_FRAME=21 };
static int growth(int level){return (level>=5)+(level>=10);}
// PokéTide IDs are contiguous within each line. Pikachu has only Raichu.
static int form_index(int partner,int stage){
 if(!stage)return -1;
 if(partner==3)return 6;
 return partner*2-(partner>3)+stage-1;
}
// Keep the original four save slots. The remaining generations are in
// Grass, Fire, Water order, matching the supplied starter sheet.
static int partner_move(int partner){
 static const uint8_t trio[]={VINE,EMBER,WATER};
 return partner<4?partner:trio[(partner-4)%3];
}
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
 int partner,hero,choice,x,y,hp,maxhp,facing,moving,flash,guard,shot;
 int ticks,kills,xp,level,wave,coins,boss_hp,spawn_in;
 int offers[3],offer_count,slots[SLOTS],used;
 uint8_t rank[CARDS],cool[HEALTH],kind[COUNT];
 // Zero keeps the native encounter. Otherwise store the roster index + 1
 // independently of the speed/health class in kind[].
 uint8_t rival[COUNT],rival_stage[COUNT];
 bool native_next;
 uint32_t rivals_left;
 int meteor,mx,my,cast_dir,cast_move;
 Effect bursts[HEALTH],impacts[8];
 unsigned next_impact;
 int warning,hazard_x,hazard_y;
 Mob m[COUNT],gems[DROPS];
 EnemyPose poses[COUNT];
 Bolt bolts[12];
#ifdef PBL_PLATFORM_EMERY
 Special special;
 EnemyShot shot_in;
 uint8_t level_wait;
 int max_enemy[COUNT];
#endif
} Game;
static Game g;
static int growth_power(int base){return base+growth(g.level);}
#ifdef PBL_PLATFORM_EMERY
static int enemy_element(int i);
#endif
#include "matchups.h"
static void face_spawn(int i){
 g.poses[i]=(EnemyPose){.facing=heading(g.x-g.m[i].x,g.y-g.m[i].y,FACE_DOWN)};
}
static void face_step(int i,int oldx,int oldy){
 g.poses[i].facing=heading(g.m[i].x-oldx,g.m[i].y-oldy,g.poses[i].facing);
}
static void face_attack(int i,int dx,int dy){
 EnemyPose *p=&g.poses[i];
 p->aim=heading(dx,dy,p->facing);
 p->attack=2;
}
static void face_cast(int move,int dx,int dy){
 g.cast_move=move;
 g.cast_dir=heading(dx,dy,g.facing);
 g.shot=2;
 // Keep looking along the shot when idle. A new step replaces this heading.
 g.facing=g.cast_dir;
 g.moving=0;
}
static int wallet,training[PARTNERS];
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
 if(world.mode==RIFT)return 3+g.level*2;
 if(world.mode==JUDGMENT)return 5+g.level*2;
 int late=g.level>12?g.level-12:0;
 int curve=7+(5*g.level+1)/2+late*(late+2)/10;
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
static void start(int partner){
 static const int hp[]={10,13,12,9};
 int hero=partner_move(partner);
 g=(Game){.mode=RUN,.partner=partner,.hero=hero,.level=1,.wave=1,.used=1};
 g.hp=g.maxhp=hp[hero]+training[partner];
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
 if(m->hp>0)return;
 m->hp=0;
 // Slots may be reused before the next combat pass. Retire every
 // projectile locked onto this defeated opponent while it still owns it.
 for(int b=0;b<12;b++)if(g.bolts[b].ttl && g.bolts[b].target==index)g.bolts[b].ttl=0;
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
static void hit(int index,int dealt){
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
 hit(index,typed_damage(power+g.rank[POWER],matchup(move_element(kind),enemy_element(index))));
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
 int damage=growth_power(strength[id]+(rank-1)*3/2);
#ifdef PBL_PLATFORM_EMERY
 // Applies to the Water starter line only. Use the current altar tier so
 // a mid-run tier increase also updates the Moves and boon previews.
 if(world.hard>=2 && g.hero==WATER && id==WATER)damage++;
 // In a solo Rift, Thunder Shock needs enough punch to reach the first
 // boon before the boss closes. Give the heavier shot a longer recovery.
 if(world.mode==RIFT && g.hero==SHOCK && id==SHOCK)damage++;
#endif
 return damage;
}
static int move_damage(int id){return damage_at_rank(id,g.rank[id]);}
static int cooldown_at_rank(int id,int rank){
 // Tenths of a second. Haste and move mastery stack up to 35%.
#ifdef PBL_PLATFORM_EMERY
 static const int interval[]={9,9,8,6,30,22,25};
#else
 static const int interval[]={8,8,7,5,28,20,23};
#endif
 int delay=interval[id];
#ifdef PBL_PLATFORM_EMERY
 if(world.mode==RIFT && id==g.hero){
  if(id==SHOCK)delay++;
  if(id==WATER && world.hard>=2)delay+=2;
 }
#endif
 return (delay*(100-5*g.rank[HASTE]-(rank>=3?10:0))+50)/100;
}
static int cooldown(int id){return cooldown_at_rank(id,g.rank[id]);}
static void cast(int id){
 int rank=g.rank[id],power=move_damage(id);
 int radius=id==VINE?48:id==BUBBLE?55:id==AURA?33:100;
#ifdef PBL_PLATFORM_EMERY
 if(world.mode==RIFT && g.hero==VINE && id==VINE)radius=54;
#endif
 int target=nearest(g.x,g.y,radius*radius);
 if(target<0)return;
 Mob *m=&g.m[target];
 int dx=m->x-g.x,dy=m->y-g.y;
 face_cast(id,dx,dy);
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
// Draw without replacement from the supplied 24 starters. Pikachu is the
// extra player choice in slot 3. Never spawn a copy of the player's partner.
static int draw_rival(unsigned draw){
 bool fresh=!g.rivals_left;
 if(fresh)g.rivals_left=((1u<<PARTNERS)-1u)&~(1u<<3)&~(1u<<g.partner);
 uint32_t pool=g.rivals_left;
#ifdef PBL_PLATFORM_EMERY
 // The eight regions with a starter trio open with a local species.
 // Other arenas can draw visitors from every generation.
 if(fresh && world.map<8){
  int first=world.map?1+world.map*3:0;
  pool&=7u<<first;
 }else if(world.map==FOREST || world.map==VOLCANO || world.mode==SHORE){
  int move=world.mode==SHORE?WATER:world.map==FOREST?VINE:EMBER;
  uint32_t local=0;
  for(int j=0;j<PARTNERS;j++)if(partner_move(j)==move)local|=1u<<j;
  if((fresh || draw%3==0) && (pool&local))pool&=local;
 }
#endif
 int count=0;
 for(uint32_t mask=pool;mask;mask&=mask-1)count++;
 int pick=draw%count;
 for(int j=0;j<PARTNERS;j++)if((pool&(1u<<j)) && pick--==0){
  g.rivals_left&=~(1u<<j);
  return j+1;
 }
 return 0;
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
  // Share the original random draw so daily spawn positions, class odds
  // and upgrade choices keep their existing random sequence.
  g.rival[slot]=g.rival_stage[slot]=0;
  if(slot){
   unsigned draw=roll(3*1024);
   g.kind[slot]=draw%3?3:5;
   if(!g.native_next)g.rival[slot]=draw_rival(draw/3);
   if(g.rival[slot]){
    int progress=g.wave;
#ifdef PBL_PLATFORM_EMERY
    if(world.judgment && progress<1+world.phase/300)progress=1+world.phase/300;
#endif
    // Store this on spawn so an existing pursuer never changes offscreen.
    g.rival_stage[slot]=(progress>=3)+(progress>=5);
    hp+=g.rival_stage[slot];
   }
   g.native_next=!g.native_next;
  }else g.kind[slot]=4;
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
  // Quick Play +3 keeps the full spawn pressure and boss scaling.
  // Smaller enemies gain 6 percentage points over +2, down from 10.
  hp=slot && world.mode==QUICK && world.hard==3?(hp*126+50)/100:enemy_health(hp);
  if(!slot){g.boss_hp=hp;reset_boss();}
#endif
  g.m[slot]=(Mob){x,y,hp};
  face_spawn(slot);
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
#ifdef PBL_PLATFORM_EMERY
// Standalone rifts have no ordinary drops. Map the damage dealt between
// successive boss HP thresholds onto the XP bar, including burst overflow.
static void rift_progress(void){
 static const int remaining[]={100,70,50,30,15};
 if(world.mode!=RIFT || g.level>4 || g.m[0].hp<=0)return;
 int from=g.boss_hp*remaining[g.level-1]/100;
 int to=g.boss_hp*remaining[g.level]/100;
 int progress=from-g.m[0].hp;
 if(progress<=0)return;
 int earned=progress>=from-to?xp_needed():progress*xp_needed()/(from-to);
 if(earned>g.xp)g.xp=earned;
}
#endif
static void collect(void){
#ifdef PBL_PLATFORM_EMERY
 // A point-blank Rift knockout can drop XP on the player. Victory is
 // resolved on the next tick, so don't open a final card over it.
 if(world.mode==RIFT && !g.m[0].hp && g.kills)return;
#endif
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
 rift_progress();
 if(g.level_wait && --g.level_wait)return;
#endif
 if(g.xp>=xp_needed()){
  g.xp-=xp_needed();g.level++;
  if(growth(g.level)>growth(g.level-1)){g.maxhp++;g.hp++;}
  draft();
#ifdef PBL_PLATFORM_EMERY
  if(g.mode==BOOST)g.level_wait=world.mode==RIFT?40:60;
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
 for(int i=0;i<COUNT;i++)if(g.poses[i].attack)g.poses[i].attack--;
 move_hero(dir*4,0);
#ifdef PBL_PLATFORM_EMERY
 if(world.cast.flash)world.cast.flash--;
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
 if(g.m[0].hp && g.warning==1){
  face_attack(0,g.hazard_x-g.m[0].x,g.hazard_y-g.m[0].y);
#ifdef PBL_PLATFORM_EMERY
  if(world.cast.count)world.cast.flash=7;
#endif
 }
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
  take_damage(boss_damage(true));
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
  int oldx=m->x,oldy=m->y;
#ifdef PBL_PLATFORM_EMERY
  if(!i && world.mode==JUDGMENT){
   // Spread 6..9 steps evenly across two seconds. Ordinary bosses
   // and the end of a long run keep the original ten steps.
   int pace=6+world.hard;
   if((g.ticks%20)*pace%20<pace)chase(m);
  }else
#endif
  if(i || g.ticks%2==0)chase(m);
  if(g.kind[i]==5 && !(g.ticks%3))chase(m);
  face_step(i,oldx,oldy);
#ifdef PBL_PLATFORM_EMERY
  }
#endif
  if(!g.guard && distance_to(m)<=(i?121:361)){
   face_attack(i,g.x-m->x,g.y-m->y);
   int loss=i?1:3,protection=10;
#ifdef PBL_PLATFORM_EMERY
   loss=i?difficulty_damage(loss):boss_damage(false);
   if(world.judgment && !i)protection=19-3*world.hard;
   take_damage(loss);
#else
   g.hp-=loss;
#endif
   g.guard=protection;g.flash=4;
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
