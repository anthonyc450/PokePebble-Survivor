#pragma once
// Element numbers match the rift type order. The roster follows the
// archive's js/data/pokedex.js and the encounter indices in world_art.py.
static int enemy_element(int i){
 if(!i){
  if(world.mode==CAVE){
   int art=boss_art();
   return art==37 || art==39 || art==34 || art==36 || art==45 || art==47 || art==48?E_DARK:E_GHOST;
  }
  if(world.judgment || (world.mode==QUICK && !world.rift))return E_GHOST;
  if(world.rift)return world.map-TYPE_BASE;
  static const uint8_t region[]={E_PSYCHIC,E_FLYING,E_WATER,E_DRAGON,E_FIRE,E_FAIRY,
    E_PSYCHIC,E_FAIRY,E_FIGHT,E_GRASS,E_ROCK,E_GROUND};
  return world.map<12?region[world.map]:E_NORMAL;
 }
 if(g.rival[i])return move_element(partner_move(g.rival[i]-1));
 if(world.judgment)return i%18;
 bool fast=g.kind[i]==5;
 if(world.mode==CAVE)return fast?E_DARK:E_GHOST;
 if(world.map==VOLCANO)return E_FIRE;
 if(world.map==CRYSTAL)return fast?E_POISON:E_ROCK;
 if(!fast)return -1;
 if(world.map==8 || world.map==FOREST)return E_GRASS;
 if(world.map>0 && world.map<8)return E_FLYING;
 return E_POISON;
}
static bool aim_enemy(int i){
 EnemyShot *p=&g.shot_in;
 Mob *m=&g.m[i];
 if(p->charge || p->travel || !m->hp || !on_screen(m->x,m->y))return false;
 int d=distance_to(m),type=enemy_element(i);
 if(type<0 || d<42*42 || d>124*124 || blocked(m->x,m->y))return false;
 *p=(EnemyShot){.x=m->x,.y=m->y,.dx=g.x-m->x,.dy=g.y-m->y,
                .source=i,.element=type,.charge=12,.wait=52};
 return true;
}
static bool boss_shot(void){
 // Replace a ground attack instead of stacking attacks on the same frame.
 if(world.judgment || (world.mode==QUICK && g.wave==2) ||
    world.volley%3!=1 || world.last_shot==world.volley || !aim_enemy(0))return false;
 world.last_shot=world.volley;world.rest=43;
 return true;
}
static int shot_axis(int a,int delta,int progress,int length){
 return a+delta*progress/length;
}
static int shot_length(const EnemyShot *p){
 return abs(p->dx)>abs(p->dy)?abs(p->dx):abs(p->dy);
}
static void enemy_shots(void){
 EnemyShot *p=&g.shot_in;
 if(p->wait)p->wait--;
 if(p->charge){
  Mob *m=&g.m[p->source];
  if(!m->hp || m->x!=p->x || m->y!=p->y){p->charge=0;return;}
  if(!--p->charge){
   p->travel=1;
   face_attack(p->source,p->dx,p->dy);
  }
  return;
 }
 if(p->travel){
  int len=shot_length(p);
  // Sweep each pixel along the original aim. Cover stops a shot even
  // if a single simulation tick would otherwise cross its edge.
  for(int k=0;k<4;k++){
   int x=shot_axis(p->x,p->dx,p->travel,len);
   int y=shot_axis(p->y,p->dy,p->travel,len);
   if(!on_screen(x,y) || blocked(x,y)){p->travel=0;return;}
   if(range2(x-g.x,y-g.y)<=8*8){
    if(!g.guard){
     int advantage=matchup(p->element,move_element(g.hero));
    take_damage(typed_damage(1,advantage)+(p->source==0));
     g.guard=advantage<0?18:12;g.flash=4;
    }
    p->travel=0;return;
   }
   if(++p->travel>len+24){p->travel=0;return;}
  }
  return;
 }
 if(p->wait || g.warning || (g.m[0].hp && !world.judgment))return;
 for(int i=1;i<COUNT;i++)if(aim_enemy(i))return;
 p->wait=6;
}
