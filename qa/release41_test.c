// Regression gates for mechanics introduced or explicitly retained in 4.1.
#define main watch_main
#include "../src/c/reefguard.c"
#undef main

static void moves_and_stats(void){
 for(int p=0;p<PARTNERS;p++)for(int h=0;h<=3;h++){
  begin_run(p,(Plan){QUICK,0,0,h},0);
  bool water=p==2 || (p>=6 && p%3==0);
  for(int lv=1;lv<=10;lv++)for(int r=1;r<=MAX_RANK;r++){
   g.level=lv;g.rank[WATER]=r;
   int base=3+(r-1)*3/2+(lv>=5)+(lv>=10);
   int expected=base+(water && h>=2);
   assert(move_damage(WATER)==expected && boon_damage(WATER,r)==expected);
   assert(damage_at_rank(BUBBLE,r)==base);
   assert(special_at_rank(HYDRO_PUMP,r)==14+r-1+(lv>=5)+(lv>=10));
  }
 }
 begin_run(2,(Plan){QUICK,0,0,1},0);
 g.x=-25;g.y=-52;
 assert(move_damage(WATER)==3);
 for(int i=0;i<20;i++)landmarks();
 assert(world.hard==2 && move_damage(WATER)==4);
 puts("Water Gun bonus, all partners, tiers, ranks, levels, altar change and previews passed.");
}
static void judgment_rules(void){
 const int gap[]={65,58,51,44},step_count[]={6,7,8,9};
 const int contact[]={3,4,5,6},guard[]={19,16,13,10};
 for(int h=0;h<4;h++){
  begin_run(1,(Plan){JUDGMENT,0,0,h},0);routes();
  int hp=g.boss_hp;
  for(int i=1;i<=gap[h];i++){
   tide();assert(g.xp==i/10+i/40 && live_count()==2);
  }
  assert(g.m[1].hp==(12*(100+10*h)+50)/100);
  assert(g.m[1].hp==g.max_enemy[1]);
  tide();assert(live_count()==3);
  strike(0,50000,WATER);assert(g.m[0].hp==hp);
  begin_run(0,(Plan){JUDGMENT,0,0,h},0);
  world.phase=1;world.rest=40;
  for(int i=0;i<20;i++)tick(0);
  assert(g.m[0].y==55-step_count[h]);
  g.maxhp=g.hp=20;g.m[0].x=g.x;g.m[0].y=g.y;
  tick(0);
  assert(g.hp==20-contact[h] && g.guard==guard[h]);
  begin_run(1,(Plan){TRAINING,0,0,h},0);
  world.elapsed=17999;tide();assert(world.judgment);
  routes();for(int i=0;i<10;i++)tide();
  assert(!g.xp && live_count()==2);
 }
 puts("Judgment XP, summon timing and health, boss immunity, movement and contact protection passed.");
}
static void preserve_boss(void){
 for(int h=0;h<4;h++){
  for(int t=0;t<18;t++){
   begin_run(3,(Plan){RIFT,0,t,h},0);
   assert(g.boss_hp==160+16*h && world.rift==1200);
   begin_run(3,(Plan){CLASSIC,0,t,h},0);
   enter_rift(t);
   assert(g.boss_hp==(125*(100+h*10)+50)/100);
  }
  for(int map=0;map<13;map++){
   begin_run(1,(Plan){QUICK,map,0,h},0);
   assert(WAVE_TICKS==350 && WAVES==6);
   g.wave=6;g.ticks=2100;routes();tide();
   assert(g.finale && g.boss_hp==420+42*h);
   assert(g.m[0].hp==g.boss_hp && !panels_open());
   for(int phase=0;phase<3;phase++){
    g.m[0].hp=g.boss_hp*(3-phase)/3;
    start_warning();
    assert(g.warning==20-phase && world.rest+g.warning==38-4*phase);
   }
   clear_field();boss_at(420);g.m[0].y=g.y;g.m[0].x=g.x;
   tick(0);assert(g.hp==g.maxhp-3 && g.guard==10);
  }
 }
 puts("All Rift types, temporary fights and Quick Play boss HP, timing, telegraphs and damage passed.");
}
static void tracking(void){
 begin_run(2,(Plan){QUICK,8,0,0},0);
 g.m[1]=(Mob){5,-16,1};g.kind[1]=3;
 g.rank[VINE]=1;g.used=2;g.slots[1]=VINE;
 combat();
 assert(!g.m[1].hp && !g.bolts[0].ttl);
 g.m[1]=(Mob){5,0,1};g.m[2]=(Mob){-5,0,1};
 for(int i=0;i<12;i++)g.bolts[i]=(Bolt){0,0,1+i%2,EMBER,4,12,0,0};
 hit(1,1);
 for(int i=0;i<12;i++)assert(g.bolts[i].ttl==(i%2?12:0));
 // Reproduce the original rightward crossing in panel (3,27).
 begin_run(0,(Plan){QUICK,8,0,0},0);world.col=3;world.row=27;map_load(8);
 g.x=-82;g.m[1]=(Mob){-230,35,30};routes();
 int steps=0;
 while(distance_to(&g.m[1])>121 && steps++<600){
  chase(&g.m[1]);
  assert(!on_screen(g.m[1].x,g.m[1].y) || !blocked(g.m[1].x,g.m[1].y));
 }
 assert(steps<=600 && distance_to(&g.m[1])<=121);
 puts("Target-specific bolt cancellation and Paldea shoreline pursuit passed.");
}
int main(void){
 moves_and_stats();judgment_rules();preserve_boss();tracking();
 return 0;
}
