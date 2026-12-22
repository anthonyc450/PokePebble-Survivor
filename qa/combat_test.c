#include <assert.h>
#include <stdio.h>
#include "../src/c/game.h"

static void encounter_setup(void){
 begin_run(0,(Plan){QUICK,0,0,0},0);
 g.kind[1]=5;
 g.m[1]=(Mob){60,0,100};
 g.shot_in.wait=0;
 g.spawn_in=250;
}
static void launch(void){
 assert(aim_enemy(1));
 for(int i=0;i<11;i++){enemy_shots();assert(!g.shot_in.travel);}
 enemy_shots();
 assert(!g.shot_in.charge && g.shot_in.travel==1);
}
static void resolve(void){
 for(int i=0;i<40 && g.shot_in.travel;i++)enemy_shots();
 assert(!g.shot_in.travel);
}
static void test_cover(void){
 encounter_setup();launch();resolve();
 assert(g.hp==g.maxhp-1 && g.guard==12);
 encounter_setup();launch();move_hero(0,10);resolve();
 assert(g.hp==g.maxhp);
 encounter_setup();launch();g.guard=12;resolve();
 assert(g.hp==g.maxhp);
 for(int i=0;i<7;i++){
  encounter_setup();terrain[i]=(Block){30,0,6,6};
  launch();resolve();assert(g.hp==g.maxhp);
 }
 encounter_setup();assert(aim_enemy(1));hit(1,200);assert(!g.shot_in.charge);
 encounter_setup();assert(aim_enemy(1));g.m[1].x--;enemy_shots();assert(!g.shot_in.charge);
 encounter_setup();g.m[1].x=21;assert(!aim_enemy(1));
 g.m[1].x=119;assert(!aim_enemy(1));
 encounter_setup();launch();g.x=99;assert(cross_panel(1,0));
 assert(!g.shot_in.travel && !g.shot_in.charge);
 encounter_setup();launch();map_load(FOREST);assert(!g.shot_in.travel);
 encounter_setup();launch();enter_rift(1);
 assert(!g.shot_in.travel && !g.shot_in.charge);
 leave_rift(false);assert(!g.shot_in.travel && !g.shot_in.charge);
 puts("Enemy wind-up, cover, fixed aim, evasion, guard, interruption and panel transitions passed");
}
static void test_types(void){
 encounter_setup();assert(enemy_element(1)==E_POISON);
 g.kind[1]=3;assert(enemy_element(1)<0);
 g.kind[1]=5;world.map=5;assert(enemy_element(1)==E_FLYING);
 world.map=8;assert(enemy_element(1)==E_GRASS);
 world.map=VOLCANO;assert(enemy_element(1)==E_FIRE);
 world.map=CRYSTAL;g.kind[1]=3;assert(enemy_element(1)==E_ROCK);
 world.mode=CAVE;assert(enemy_element(1)==E_GHOST);
 g.kind[1]=5;assert(enemy_element(1)==E_DARK);
 for(int type=0;type<18;type++){
  begin_run(0,(Plan){RIFT,0,type,0},0);
  assert(enemy_element(0)==type);
  world.volley=1;
  assert(boss_shot() && !boss_shot());
  assert(g.shot_in.element==type && g.shot_in.source==0);
 }
 puts("Regional enemies and all 18 rift projectile types passed");
}
static void test_warning(void){
 encounter_setup();g.wave=6;g.finale=true;boss_at(420);
 for(int phase=0;phase<3;phase++){
  g.m[0].hp=420-140*phase;
  for(int shape=0;shape<4;shape++){
   g.x=0;g.y=0;start_warning();
   assert(hazard()==shape && in_warning());
   assert(g.warning==20-phase && world.rest+g.warning==38-4*phase);
   if(shape==1)move_hero(16,0);
   else {move_hero(0,-10);move_hero(0,-10);}
   assert(!in_warning());
   g.ticks+=52;assert(hazard()==shape && !in_warning());
  }
 }
 for(int dodge=0;dodge<2;dodge++){
  begin_run(0,(Plan){RIFT,0,0,0},0);
  g.used=0;g.m[0].y=-70;g.m[0].x=0;
  for(int i=0;i<12;i++)tick(0);
  assert(g.warning==20 && hazard()==0);
  g.mode=PAUSE;tick(0);assert(g.warning==20);g.mode=RUN;
  if(dodge){move_hero(0,-10);move_hero(0,-10);}
  for(int i=0;i<19;i++)tick(0);
  assert(g.warning==1 && g.hp==g.maxhp);
  tick(0);assert(!g.warning && g.hp==g.maxhp-(dodge?0:3));
 }
 puts("Fixed boss warnings, alternating dodge directions, timing and damage passed");
}
static void test_leveling(void){
 encounter_setup();g.xp=35;collect();
 assert(g.mode==BOOST && g.level==2 && g.xp==28);
 choose(2);
 for(int t=1;t<40;t++){collect();assert(g.mode==RUN && g.xp==28);}
 collect();assert(g.mode==BOOST && g.level==3 && g.xp==19);
 for(int mode=0;mode<MODES;mode++){
  begin_run(0,(Plan){mode,0,0,0},0);
  int prev=0;
  for(int l=1;l<=120;l++){
   g.level=l;assert(xp_needed()>prev);prev=xp_needed();
  }
 }
 begin_run(0,(Plan){QUICK,0,0,0},0);
 for(int boundary=1;boundary<=6;boundary++){
  g.ticks=boundary*350;g.m[0].hp=0;routes();tide();
  if(boundary==1 || boundary==3 || boundary==6)assert(g.m[0].hp>0);
  else assert(!g.m[0].hp);
 }
 assert(g.finale && g.boss_hp==420);
 puts("XP thresholds, overflow, four-second draft spacing and six 35-second waves passed");
}
// One horizontal hold and up to four taps in either order. Reserve
// 300 ms for reaction, 300 ms for hold recognition and 200 ms per tap.
static bool escape(int x,int y){
 for(int taps=0;taps<=4;taps++)for(int vertical=-1;vertical<=1;vertical+=2){
  for(int order=0;order<2;order++)for(int dir=-1;dir<=1;dir+=2){
   for(int steps=0;steps<=12-2*taps;steps++){
    g.x=x;g.y=y;
    if(order)move_hero(steps*4*dir,0);
    move_hero(0,taps*10*vertical);
    if(!order)move_hero(steps*4*dir,0);
    if(!in_warning())return true;
   }
  }
 }
 return false;
}
static void test_escape(void){
 begin_run(0,(Plan){QUICK,0,0,0},0);world.travel=false;
 int total=0,missed=0;
 for(int map=0;map<31;map++){
  map_load(map);
  for(int y=-77;y<=77;y+=2)for(int x=-89;x<=89;x+=2){
   if(blocked(x,y))continue;
   g.hazard_x=x;g.hazard_y=y;
   for(world.attack=0;world.attack<4;world.attack++){
    total++;
    if(!escape(x,y) && ++missed<5)
     fprintf(stderr,"Tight position map %d at %d,%d shape %d\n",map,x,y,world.attack);
   }
  }
 }
 printf("Boss dodges on 31 layouts, %d samples, %d unreachable\n",total,missed);
 assert(!missed);
}
int main(void){
 test_cover();test_types();test_warning();test_leveling();test_escape();
}
