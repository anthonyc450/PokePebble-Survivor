#pragma once
// Element indices also address the 18 rift arenas and shot palettes.
enum { E_NORMAL,E_FIRE,E_WATER,E_GRASS,E_ELECTRIC,E_ICE,E_FIGHT,E_POISON,
       E_GROUND,E_FLYING,E_PSYCHIC,E_BUG,E_ROCK,E_GHOST,E_DRAGON,E_DARK,
       E_STEEL,E_FAIRY };
static int move_element(int kind){
 if(kind==EMBER)return E_FIRE;
 if(kind==VINE)return E_GRASS;
 if(kind==WATER || kind==BUBBLE)return E_WATER;
 return E_NORMAL;
}
#ifndef PBL_PLATFORM_EMERY
static int enemy_element(int i){
 return g.rival[i]?move_element(partner_move(g.rival[i]-1)):E_NORMAL;
}
#endif
static int strong_against(int element){
 return element==E_FIRE?E_GRASS:element==E_GRASS?E_WATER:element==E_WATER?E_FIRE:-1;
}
static int matchup(int attack,int defense){
 if(attack<=0 || defense<=0)return 0;
 if(strong_against(attack)==defense)return 1;
 if(strong_against(defense)==attack)return -1;
 return 0;
}
static int typed_damage(int damage,int advantage){
 if(advantage>0)return (3*damage+1)/2;
 if(advantage<0 && damage>1)return (3*damage+2)/4;
 return damage;
}
