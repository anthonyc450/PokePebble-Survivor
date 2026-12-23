#pragma once
#include <string.h>
enum { QUICK,CLASSIC,ENDLESS,DAILY,MEGA,CAVE,EXTRACT,SHORE,RIFT,JUDGMENT,FUSION,TRAINING,RANDOM_RUN,MODES };
enum { FOREST=9,CRYSTAL,VOLCANO,CYCLE,TYPE_BASE=12,RUINS=30 };
enum { TREE,RUIN,PINE,LAMP,HEDGE,PALM,GEM,DEAD };
enum { CLEAR,SUN,RAIN,SNOW,SAND,FOG };
typedef struct {const char *name; uint8_t floor,accent,water,prop,weather;} Scene;
// Native two-bit RGB channels and opaque alpha. First twelve match the region and biome indices.
static const Scene scenes[]={
 {"Kanto",0xc4,0xd9,0xc7,TREE,CLEAR},{"Johto",0xe9,0xd5,0xc6,RUIN,CLEAR},
 {"Hoenn",0xc9,0xda,0xc7,TREE,RAIN},{"Sinnoh",0xef,0xdb,0xcb,PINE,SNOW},
 {"Unova",0xd6,0xea,0,LAMP,CLEAR},{"Kalos",0xd8,0xf9,0xdb,HEDGE,CLEAR},
 {"Alola",0xf9,0xfe,0xcb,PALM,SUN},{"Galar",0xd5,0xe9,0,PINE,CLEAR},
 {"Paldea",0xea,0xf9,0xd7,GEM,CLEAR},{"Shady Forest",0xc4,0xd8,0xc6,TREE,CLEAR},
 {"Crystal Cave",0xd1,0xd7,0xc6,GEM,FOG},{"Ash Volcano",0xd0,0xe4,0xf4,DEAD,SUN},
 {"Eternal Meadow",0xd8,0xe9,0,TREE,CLEAR},{"Igneous Volcano",0xd4,0xe4,0xf4,DEAD,SUN},
 {"Sea Grotto",0xc6,0xdb,0xc7,GEM,RAIN},{"Emerald Jungle",0xc8,0xd9,0xd4,TREE,CLEAR},
 {"Volt Plant",0xd5,0xfc,0xf8,GEM,RAIN},{"Eternal Glacier",0xeb,0xff,0xdb,GEM,SNOW},
 {"Ancient Dojo",0xe5,0xf9,0,RUIN,CLEAR},{"Toxic Swamp",0xd1,0xe7,0xe3,DEAD,CLEAR},
 {"Red Desert",0xe5,0xf9,0xd4,DEAD,SAND},{"Sky Peak",0xdb,0xff,0,TREE,CLEAR},
 {"Mind Temple",0xd6,0xf7,0,GEM,CLEAR},{"Hive Forest",0xd4,0xe8,0xd8,TREE,CLEAR},
 {"Ancient Quarry",0xd5,0xea,0,DEAD,SAND},{"Gloomy Graveyard",0xc1,0xd6,0,DEAD,FOG},
 {"Dragon Sanctuary",0xc1,0xd7,0xd3,GEM,CLEAR},{"Dark Alley",0xc0,0xd5,0,DEAD,CLEAR},
 {"Steel Fortress",0xd6,0xeb,0,GEM,CLEAR},{"Enchanted Forest",0xd9,0xfb,0xdb,TREE,CLEAR},
 {"Ruins of Judgment",0xd5,0xea,0,DEAD,FOG}
};
typedef struct {int mode,region,type,hard;} Plan;
static Plan plan;
typedef struct {
 int mode,map,home,type,hard,elapsed,phase,remaining,hold,altar,candles,loot;
 int portal,rift,return_x,return_y,round,wait,pattern,weather,bonus;
 int volley,attack,windup,rest,last_shot;
 bool judgment,cycling,travel;
 int col,row,slide;
 uint32_t seed;
} World;
static World world;
static int utc_day;
static int roll(int n){
 if(world.mode!=DAILY)return rand()%n;
 world.seed=world.seed*1664525u+1013904223u;
 return (world.seed>>8)%(unsigned)n;
}
static int minval(int x,int y){return x<y?x:y;}
static bool panels_open(void){
 return world.travel && !world.rift && !world.judgment && !g.finale && world.mode!=CAVE;
}
static void layout_at(Block *out,int map,int col,int row){
 unsigned v=map+(unsigned)col*37u+(unsigned)row*73u;
 int x=v?63+v*7%12:80,y=v?60+v*11%5:72;
 int rx=v?32+v*13%12:40,ry=v?17+v*7%10:34;
 if(panels_open() && !v){x=74;y=64;ry=25;}
 int mirror=v%2?-1:1;
 for(int i=0;i<4;i++){
  int a=i&1?1:-1,b=i&2?1:-1;
  out[i]=(Block){a*(x+(v?i%2*4:0)),b*y,9,12};
 }
 out[4]=(Block){-rx,mirror*ry,7,5};
 out[5]=(Block){rx,-mirror*ry,7,5};
 int water=scenes[map].water?(v?10+v*3%6:18):0;
 out[6]=(Block){-101+water,panels_open()?mirror*22:0,water,panels_open()?8:15};
}
static void map_load(int map){
 g.shot_in=(EnemyShot){.wait=35};
 world.map=map;goal=-1;
 layout_at(terrain,map,world.col,world.row);
 if(blocked(g.x,g.y)){g.x=0;g.y=0;}
 for(int i=0;i<COUNT;i++)if(g.m[i].hp && blocked(g.m[i].x,g.m[i].y)){
  g.m[i].x=0;g.m[i].y=g.y>0?-60:60;
  face_spawn(i);
 }
}
#include "panels.h"
static void reset_world(void){
 world=(World){0};
 map_load(0);
}
static int mega_scale(void){return 200+minval(100,g.ticks/150);}
static int enemy_health(int base){
 int k=100+world.hard*10;
 if(world.mode==MEGA)k=k*mega_scale()/100;
 if(world.mode==ENDLESS)k=k*(100+5*minval(9999,g.wave-1))/100;
 if(world.mode==CAVE && g.wave>21){
  for(int f=21;f<g.wave && k<2000;f+=3)k=k*112/100;
 }
 return (base*k+50)/100;
}
static bool expedition(void){return world.mode==EXTRACT || world.mode==SHORE;}
static void reward(int coins){
 if(world.mode==TRAINING || world.mode==ENDLESS || world.judgment || expedition())return;
 world.bonus+=coins*world.hard;
 g.coins+=coins+world.bonus/5;world.bonus%=5;
}
static int difficulty_tier(void){
 static const int from[]={0,75,150,240,340,450};
 int tier=1;
 while(tier<6 && world.elapsed>=10*from[tier])tier++;
 return tier<6?tier:6+(world.elapsed-4500)/1200;
}
static int cave_floor(void){return 1+(g.wave-1)/3;}
static int boss_art(void){
 static const uint8_t ghosts[]={37,38,39,35,40,41,0,34,42,36,43,44,45,46,47,48,49};
 if(world.mode==CAVE){
  int f=cave_floor();
  return f==7?-1:ghosts[f<7?f-1:7+(f-8)%10];
 }
 if(world.mode==QUICK && !world.rift)return -1;
 return world.map;
}
static void reset_boss(void){
 world.attack=world.pattern;world.volley=0;world.windup=0;
 world.last_shot=0;
 world.rest=world.judgment?20:12;
 g.warning=0;
}
static int hazard(void){return world.attack;}
static void start_warning(void){
 int phase=(3*g.m[0].hp<=2*g.boss_hp)+(3*g.m[0].hp<=g.boss_hp);
 int n=world.volley++;
 bool tutorial=world.mode==QUICK && g.wave==2 && !g.finale;
 // Save the shape and center until impact. The first miniboss teaches
 // the circle. Later fights alternate directions and speed up at low HP.
 if(tutorial)world.attack=0;
 else if(world.judgment || g.finale)world.attack=(world.pattern+n)%4;
 else world.attack=(world.pattern+(n%2?(1+n/2%3):0))%4;
 world.windup=tutorial?20:20-phase;
 int period=tutorial?44:(g.finale?38:43)-4*phase;
 world.rest=period-world.windup;
 g.warning=world.windup;
 g.hazard_x=g.x;g.hazard_y=g.y;
}
static bool in_warning(void){
 int dx=abs(g.x-g.hazard_x),dy=abs(g.y-g.hazard_y);
 switch(hazard()){
  case 1:return dx<10 || abs(dx-52)<10;
  case 2:return dy<13;
  case 3:return abs(g.x+g.y-g.hazard_x-g.hazard_y)<16;
  default:return dx*dx+dy*dy<=256;
 }
}
static int clamp_wave(void){return g.wave>6?6:g.wave;}
static int difficulty_damage(int loss){
 if(world.mode==MEGA)return (loss*mega_scale()+50)/100;
 if(world.mode==CAVE && g.wave>21)return loss+minval(9,(g.wave-21)/12);
 return loss;
}
