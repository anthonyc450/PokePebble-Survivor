// Time 2 regression checks for the playable update, including the real step timer.
#define main pebble_main
#include "../src/c/reefguard.c"
#undef main

static void next_timer(void){
 assert(timer && handle.cb==step);
 handle.cb=NULL;
 step(NULL);
}
static void redraw_test(void){
 GContext c={0};
 cx=100;cy=114;
 for(int turn=-1;turn<=1;turn++){
  view_turn=turn;
  begin_run(3,(Plan){JUDGMENT,0,0,2},0);
  draw(NULL,&c);
  step(NULL);
  assert(g.ticks==1 && frame_pending);
  Game paused=g;
  World frozen=world;
  for(int i=0;i<100;i++)next_timer();
  assert(!memcmp(&paused,&g,sizeof g) && !memcmp(&frozen,&world,sizeof world));
  up=true;
  focus_changed(false);
  assert(!up && !down);
  draw(NULL,&c);
  for(int i=0;i<100;i++)next_timer();
  assert(!memcmp(&paused,&g,sizeof g) && !memcmp(&frozen,&world,sizeof world));
  focus_changed(true);
  draw(NULL,&c);draw(NULL,&c);
  next_timer();
  assert(g.ticks==2 && frame_pending && !up && !down);
  draw(NULL,&c);
  next_timer();
  assert(g.ticks==3);
  app_timer_cancel(timer);timer=NULL;
  draw(NULL,&c);
 }
 puts("Timed play waits for redraw and focus and resumes once in each orientation.");
}
static void judgment_test(void){
 for(int h=0;h<4;h++){
  for(int level=1;level<=11;level++){
   begin_run(3,(Plan){JUDGMENT,0,0,h},0);
   g.level=level;
   world.phase=38;
   for(int i=39;i<=41;i++){
    tide();
    assert(g.xp==(i>=40)*(1+(level<10)));
   }
  }
  begin_run(3,(Plan){TRAINING,0,0,h},0);
  judgment();world.phase=39;tide();
  assert(!g.xp);
 }
 puts("Judgment bonus stops at level 10 and never enters long-run finales.");
}
static void rift_test(void){
 for(int p=0;p<PARTNERS;p++)for(int h=0;h<4;h++){
  training[p]=2;
  begin_run(p,(Plan){QUICK,0,0,h},0);
  int id=g.hero,hp=g.maxhp,power=move_damage(id),delay=cooldown(id);
  enter_rift(0);
  assert(g.maxhp==hp && move_damage(id)==power && cooldown(id)==delay);
  leave_rift(true);
  assert(g.maxhp==hp);
  begin_run(p,(Plan){RIFT,0,0,h},0);
  assert(g.hp==hp+(id==SHOCK) && g.maxhp==g.hp);
  assert(move_damage(id)==power+(id==SHOCK));
  assert(boon_damage(id,1)==move_damage(id));
  assert(cooldown(id)==delay+(id==SHOCK)+2*(id==WATER && h>=2));
  assert(g.boss_hp==160+16*h);
  g.m[0].y=g.y-54;
  cast(id);
  assert(g.cool[id]==cooldown(id));
  for(int i=0;i<5;i++)combat();
  assert(g.m[0].hp==g.boss_hp-move_damage(id));
  if(id==VINE){
   g.m[0].y=g.y-55;g.cool[id]=0;
   cast(id);assert(!g.cool[id]);
  }
  training[p]=0;
 }
 puts("All starter lines, Lab training, damage previews, reach, cooldowns and temporary rifts passed.");
}
static void quick_test(void){
 for(int h=0;h<4;h++)for(int w=1;w<=6;w++){
  begin_run(2,(Plan){QUICK,0,0,h},0);
  g.wave=w;
  routes();
  for(int i=1;i<COUNT;i++){
   spawn(i,i);
   assert(g.m[i].hp>0);
   int hp=3+2*(w-1)+(w>=4?w-2:0)+g.rival_stage[i]+(g.kind[i]==5?2+w/4:0);
   int scale=h==3?126:100+10*h;
   assert(g.m[i].hp==(hp*scale+50)/100);
   assert(g.max_enemy[i]==g.m[i].hp);
  }
  g.finale=true;spawn(0,0);assert(g.boss_hp==420+42*h);
 }
 puts("Quick Play health curves and unchanged boss HP passed for every wave and difficulty.");
}
int main(void){
 redraw_test();judgment_test();rift_test();quick_test();
 return 0;
}
