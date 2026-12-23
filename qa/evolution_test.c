#define main watch_main
#include "../src/c/reefguard.c"
#undef main

static void evolve_all(void){
 bool seen[EVOLVED_FORMS]={0};
 GContext c={0};
 for(int p=0;p<PARTNERS;p++){
  begin_run(p,(Plan){QUICK,0,0,0},0);
  int hp=g.hp,attack=move_damage(g.hero);
  for(int stage=1;stage<=2;stage++){
   g.level=5*stage-1;g.level_wait=0;g.xp=xp_needed()+2;
   g.spawn_in=100;
   int tick=g.ticks;
   step(NULL);
   assert(g.mode==BOOST && g.level==5*stage && g.xp==2);
   assert(g.maxhp==hp+stage && g.hp==g.maxhp && move_damage(g.hero)==attack+stage);
   int slot=partner_actor()-EVOLVED_START;
   assert(slot==form_index(p,stage) && slot>=0 && slot<EVOLVED_FORMS);
   assert(seen[slot]==(p==3 && stage==2));seen[slot]=true;
   assert(strlen(form_name(partner_actor()))>=4);
   assert(evolution_frame==1 && timer==&handle && handle.cb==animate_evolution);
   press(BUTTON_ID_SELECT,NULL);assert(!boon_open && evolution_frame==1);
   for(int f=0;f<EVOLUTION_FRAMES;f++){
    assert(evolution_frame==f+1 && g.ticks==tick+1 && handle.cb==animate_evolution);
    view_turn=(p%3)-1;
    draw(NULL,&c);
    handle.cb=NULL;animate_evolution(NULL);
   }
   assert(!timer && !evolution_frame && g.mode==BOOST);
   press(BUTTON_ID_SELECT,NULL);assert(boon_open && g.mode==BOOST);
   press(BUTTON_ID_SELECT,NULL);assert(!boon_open && g.mode==RUN && timer);
   app_timer_cancel(timer);timer=NULL;
   // Isolate growth from the card selected to test input.
   g.rank[g.hero]=1;g.hp=g.maxhp=hp+stage;
  }
  assert(!strcmp(form_name(partner_actor()),p==3?"Raichu":form_names[form_index(p,2)]));
  start(p);assert(partner_actor()==roster_actor(p) && g.hp==hp && move_damage(g.hero)==attack);
 }
 for(int j=0;j<EVOLVED_FORMS;j++)assert(seen[j]);
 assert(!strcmp(form_names[0],"Charmeleon") && !strcmp(form_names[1],"Charizard"));
 assert(!strcmp(form_names[48],"Inteleon"));
 view_turn=0;
 puts("All 25 lines, 49 distinct evolutions, timed effects, paused combat, cards and restarts passed.");
}
static void rival_waves(void){
 for(int mode=0;mode<MODES;mode++){
  if(mode==RIFT)continue;
  begin_run(3,(Plan){mode,0,0,0},123);
  routes();
  for(int wave=1;wave<=6;wave++){
   int stage=(wave>=3)+(wave>=5);
   g.wave=wave;world.phase=300*(wave-1);
   g.native_next=false;spawn(wave,8);
   int p=g.rival[wave]-1;
   assert(p>=0 && p!=3 && g.rival_stage[wave]==stage);
   assert(enemy_actor(wave,3)==form_actor(p,stage));
   assert(g.max_enemy[wave]==g.m[wave].hp);
   assert(enemy_element(wave)==move_element(partner_move(p)));
   assert(!g.rival_stage[1]);
  }
  spawn(6,8);assert(!g.rival_stage[6] && !g.rival[6]);
 }
 begin_run(3,(Plan){CLASSIC,0,0,0},0);g.wave=5;routes();
 bool seen[PARTNERS]={0};
 for(int j=0;j<24;j++){
  spawn(1,8);int p=g.rival[1]-1;
  assert(p>=0 && p!=3 && !seen[p]);seen[p]=true;
  assert(enemy_actor(1,3)==form_actor(p,2));
  spawn(1,8);assert(enemy_actor(1,3)==3);
 }
 spawn(1,8);
 int actor=enemy_actor(1,3);
 g.x=99;assert(cross_panel(1,0) && enemy_actor(1,3)==actor);
 enter_rift(E_FIRE);assert(!g.rival[1] && !g.rival_stage[1]);
 leave_rift(false);assert(enemy_actor(1,3)==actor);
 g.level=4;g.xp=xp_needed()+2;int hp=g.maxhp;
 enter_rift(E_WATER);collect();assert(g.mode==BOOST && g.level==5);
 g.offers[0]=VINE;choose(0);leave_rift(false);
 assert(g.level==5 && g.xp==2 && g.maxhp==hp+1 && g.hp==g.maxhp);
 assert(g.rank[VINE] && g.used==2 && g.slots[1]==VINE && !strcmp(form_name(partner_actor()),"Raichu"));
 puts("Rival stages, slot reuse, panel travel and rift restoration passed.");
}
static void type_chart(void){
 static const int damage[][4]={{4,6,3,4},{3,4,6,4},{6,3,4,4},{4,4,4,4}};
 for(int atk=0;atk<4;atk++)for(int def=0;def<4;def++){
  begin_run(3,(Plan){QUICK,0,0,0},0);
  g.m[1]=(Mob){18,0,100};g.rival[1]=def==3?0:def+1;
  g.rank[POWER]=1;
  strike(1,3,atk);assert(100-g.m[1].hp==damage[atk][def]);
  strike(1,3,atk==WATER?BUBBLE:atk);
  assert(100-g.m[1].hp==2*damage[atk][def]);
  for(int j=0;j<2;j++){
   g.level=j?10:1;g.rank[BOON_BASE+atk]=1;
   assert(boon_damage(BOON_BASE+atk,1)==special_power(atk)+1);
   g.special=(Special){0};g.m[1].hp=100;
   assert(fire_special(atk));
   assert(100-g.m[1].hp==typed_damage(special_power(atk)+1,damage[atk][def]-4));
  }
  for(int source=0;source<=1;source++){
   begin_run(def,(Plan){QUICK,0,0,0},0);
   g.shot_in=(EnemyShot){.x=-6,.y=0,.dx=60,.element=move_element(atk),.travel=1,.source=source};
   enemy_shots();
   assert(g.maxhp-g.hp==(damage[atk][def]>4?2:1)+(source==0));
   assert(g.guard==(damage[atk][def]<4?18:12));
  }
 }
 begin_run(3,(Plan){QUICK,0,0,0},0);
 g.m[1]=(Mob){5,0,30};g.rival[1]=2;
 g.m[2]=(Mob){-5,0,30};g.rival[2]=3;
 area(0,0,20,4,EMBER);
 assert(g.m[1].hp==24 && g.m[2].hp==27);
 puts("Type triangle, neutral damage, power, basics, specials, area hits and returning fire passed.");
}
int main(void){
 cx=100;cy=114;
 evolve_all();rival_waves();type_chart();
 return 0;
}
