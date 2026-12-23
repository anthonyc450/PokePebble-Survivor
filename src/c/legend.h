#pragma once
// Index matches the first 31 entries in world_art.py. A cast stays in World
// so an interrupted encounter can resume with exactly its original footprint.
enum { L_SLAM,L_STAR,L_FIRE,L_WATER,L_LEAF,L_DARK,L_ZAP };
enum { L_DISC,L_COLUMN,L_WAVE,L_SLASH,L_BACKSLASH,L_GEM };
typedef struct {int8_t x,y;uint8_t kind,r;} Strike;
typedef struct {uint8_t id,count,flash;bool second;Strike zone[5];} LegendCast;
typedef struct {const char *move;uint8_t fx;} Signature;
static const Signature signatures[]={
 {"Psystrike",L_DARK},{"Aeroblast",L_WATER},{"High Tide",L_WATER},{"Time Rift",L_STAR},
 {"Blue Flare",L_FIRE},{"Geomancy",L_LEAF},{"Sunsteel",L_STAR},{"Blade Rush",L_STAR},
 {"Collision",L_SLAM},{"Time Bloom",L_LEAF},{"Rock Tomb",L_SLAM},{"Fault Line",L_FIRE},
 {"Crush Grip",L_SLAM},{"Fire Wing",L_FIRE},{"Aurora",L_WATER},{"Seed Flare",L_LEAF},
 {"Volt Fork",L_ZAP},{"Ice Shard",L_WATER},{"Rock Slide",L_SLAM},{"Venom Pool",L_DARK},
 {"Sand Spire",L_SLAM},{"Cyclone",L_LEAF},{"Mirage",L_DARK},{"Tech Blast",L_ZAP},
 {"Diamond",L_STAR},{"Shadow Rip",L_DARK},{"Ascent",L_LEAF},{"Dark Void",L_DARK},
 {"Iron Grid",L_SLAM},{"Volt Cage",L_ZAP},{"Judgment",L_STAR}
};
static void add_strike(LegendCast *c,int kind,int x,int y,int r){
 c->zone[c->count++]=(Strike){x,y,kind,r};
}
static void twins(LegendCast *c,int kind,int x,int y,int r){
 add_strike(c,kind,x,y,r);add_strike(c,kind,-x,-y,r);
}
static bool strike_hits(const Strike *s,int x,int y){
 x-=s->x;y-=s->y;
 switch(s->kind){
  case L_COLUMN:return abs(x)<=s->r;
  case L_WAVE:return abs(y)<=s->r;
  case L_SLASH:return abs(x+y)<=s->r;
  case L_BACKSLASH:return abs(x-y)<=s->r;
  case L_GEM:return abs(x)+abs(y)<=s->r;
  default:return x*x+y*y<=s->r*s->r;
 }
}
static bool legend_hits(const LegendCast *c,int x,int y){
 for(int i=0;i<c->count;i++)if(strike_hits(&c->zone[i],x,y))return true;
 return false;
}
// PokeTide regional finales use circles, columns, tides and lanes. The port
// extends them and the rift encounters with individual alternating patterns.
// All offsets are relative to the locked player position, never the camera.
static void compose_cast(LegendCast *c,int id,int turn,bool second){
 *c=(LegendCast){.id=id,.second=second};
 int side=turn%2?-1:1,slash=turn%2?L_BACKSLASH:L_SLASH;
 int axis=turn%2?L_WAVE:L_COLUMN;
 int d=second?32:45;
 switch(id){
 case 0: // Mewtwo: orbiting psychic bursts
  add_strike(c,L_DISC,0,0,16);twins(c,L_DISC,30,side*30,13);
  if(second)twins(c,L_DISC,30,-side*30,10);
  break;
 case 1: // Lugia: columns close in from the wings
  add_strike(c,L_COLUMN,0,0,9);twins(c,L_COLUMN,d+side*6,0,7);break;
 case 2: // Kyogre: a second wave rolls in from alternating shores
  add_strike(c,L_WAVE,0,0,12);add_strike(c,L_WAVE,0,side*42,8);
  if(second)add_strike(c,L_WAVE,0,-side*34,6);
  break;
 case 3: // Dialga: split time lanes
  add_strike(c,slash,0,0,12);twins(c,slash,d+10,0,8);break;
 case 4: // Reshiram: a plume and two spreading embers
  add_strike(c,L_COLUMN,0,0,8);twins(c,L_DISC,d,side*12,14);
  if(second)twins(c,L_DISC,30,side*36,11);
  break;
 case 5: // Xerneas: branching antlers
  add_strike(c,L_GEM,0,0,18);twins(c,L_GEM,34,0,13);
  if(second)twins(c,L_GEM,0,34+side*5,13);
  else add_strike(c,L_GEM,0,side*34,13);
  break;
 case 6: // Solgaleo: rays and a solar core
  add_strike(c,axis,0,0,6);add_strike(c,L_DISC,0,0,second?19:15);
  if(second)add_strike(c,slash,0,0,7);
  break;
 case 7: // Zacian: scissor cut, then a heavier finishing cut
  add_strike(c,L_SLASH,0,0,side>0?10:6);add_strike(c,L_BACKSLASH,0,0,side>0?6:10);
  if(second)add_strike(c,L_GEM,0,0,17);
  break;
 case 8: // Koraidon: charge with a displaced impact crater
  add_strike(c,L_WAVE,0,0,8);add_strike(c,L_DISC,side*19,0,19);
  if(second)add_strike(c,L_DISC,-side*38,0,15);
  break;
 case 9: // Celebi: buds trace the hands of a clock
  add_strike(c,L_DISC,0,0,12);add_strike(c,L_DISC,0,-32,12);
  add_strike(c,L_DISC,32*side,0,12);
  if(second)add_strike(c,L_DISC,0,32,12);
  break;
 case 10: // Regirock: staggered boulders
  add_strike(c,L_GEM,0,0,16);twins(c,L_DISC,40,side*15,17);
  if(second)twins(c,L_DISC,0,40,13);
  break;
 case 11: // Groudon: fissure with two lava vents
  add_strike(c,slash,0,0,13);twins(c,L_DISC,side*21,21,second?16:11);break;
 case 12: // Regigigas: two fists close on the central slam
  add_strike(c,L_DISC,0,0,16);twins(c,L_DISC,d,0,side>0?16:12);break;
 case 13: // Moltres: V-shaped wings
  add_strike(c,L_DISC,0,0,13);
  for(int i=-1;i<=1;i+=2){
   add_strike(c,L_DISC,i*24,side*16,13);
   if(second)add_strike(c,L_DISC,i*48,side*32,13);
  }
  break;
 case 14: // Suicune: paired crests on a ribbon of water
  add_strike(c,L_WAVE,0,0,7);twins(c,L_DISC,28,side*28,second?17:12);break;
 case 15: // Shaymin: growing seed pods
  add_strike(c,L_DISC,0,0,11);twins(c,L_DISC,0,d,14);
  if(second)twins(c,L_DISC,side*30,12,11);
  else add_strike(c,L_DISC,side*36,0,11);
  break;
 case 16: // Zapdos: forked lightning
  add_strike(c,L_COLUMN,0,0,6);add_strike(c,slash,0,0,8);
  if(second)add_strike(c,L_COLUMN,side*39,0,6);
  break;
 case 17: // Articuno: a descending line of ice crystals
  add_strike(c,L_GEM,0,0,18);twins(c,L_GEM,side*23,23,18);
  if(second)twins(c,L_GEM,side*46,46,18);
  break;
 case 18: // Terrakion: a rolling wall of stone
  add_strike(c,L_DISC,0,0,15);twins(c,L_GEM,0,32,17);
  if(second)add_strike(c,L_COLUMN,side*33,0,7);
  else add_strike(c,L_GEM,side*30,0,12);
  break;
 case 19: // Nihilego: offset pools leave narrow channels
  add_strike(c,L_DISC,0,0,14);twins(c,L_DISC,side*16,36,17);
  if(second)twins(c,L_DISC,side*44,-12,14);
  break;
 case 20: // Landorus: sand pillars split the field
  add_strike(c,L_GEM,0,0,second?19:16);twins(c,L_COLUMN,32+side*6,0,8);break;
 case 21: // Tornadus: spiralling gusts
  add_strike(c,L_DISC,0,0,12);twins(c,L_DISC,side*36,8,12);
  twins(c,L_DISC,-10*side,36,second?19:13);break;
 case 22: // Mew: mirrored copies switch axes
  add_strike(c,L_DISC,0,0,13);
  twins(c,L_DISC,side>0?0:36,side>0?36:0,13);
  if(second)add_strike(c,slash,0,0,8);
  break;
 case 23: // Genesect: a cannon and a parallel afterbeam
  add_strike(c,axis,0,0,8);add_strike(c,axis,38,38,5);
  if(second)add_strike(c,axis,-38,-38,5);
  break;
 case 24: // Diancie: cut gems straddle a laser
  add_strike(c,slash,0,0,8);twins(c,L_GEM,36,0,16);
  if(second)twins(c,L_GEM,0,36,16);
  break;
 case 25: // Giratina: a tear flanked by two displaced shadows
  add_strike(c,L_DISC,0,0,15);twins(c,slash,d,0,9);break;
 case 26: // Rayquaza: corkscrew through the diagonal
  add_strike(c,slash,0,0,9);twins(c,L_DISC,side*24,-24,second?20:15);break;
 case 27: // Darkrai: expanding void with a safe gap
  add_strike(c,L_DISC,0,0,second?19:17);
  twins(c,L_WAVE,0,42+side*4,8);break;
 case 28: // Registeel: iron bars
  add_strike(c,L_COLUMN,0,0,7);twins(c,L_WAVE,0,d+side*4,6);break;
 case 29: // Tapu Koko: a live wire surrounded by four electrodes
  add_strike(c,axis,0,0,6);
  twins(c,L_GEM,26,26,second?18:12);twins(c,L_GEM,26,-26,second?18:12);break;
 case 30: // Arceus: pillars, crossing beams, nova
  switch(turn%3){
   case 0:add_strike(c,L_COLUMN,0,0,7);twins(c,L_COLUMN,48,0,6);
          add_strike(c,L_DISC,0,0,second?18:13);break;
   case 1:add_strike(c,L_COLUMN,0,0,6);add_strike(c,L_WAVE,0,0,6);
          if(second)twins(c,L_DISC,side*32,32,14);
          break;
   default:add_strike(c,L_DISC,0,0,second?19:16);twins(c,L_GEM,36,0,15);
           twins(c,L_GEM,0,36,15);break;
  }
  break;
 }
}
