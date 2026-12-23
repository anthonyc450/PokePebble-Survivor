// gcc -O2 -Iqa qa/legendary_test.c -o /tmp/legends && /tmp/legends
#define main watch_main
#include "../src/c/reefguard.c"
#undef main
static GContext ctx;
static void setup(int id){
 if(id==RUINS)begin_run(3,(Plan){JUDGMENT,0,0,0},0);
 else if(id>=TYPE_BASE)begin_run(3,(Plan){RIFT,0,id-TYPE_BASE,0},0);
 else{
  begin_run(3,(Plan){CLASSIC,id,0,0},0);
  g.finale=true;world.travel=false;boss_at(100);
 }
 g.used=0;g.x=g.y=0;g.ticks=40;
 assert(g.mode==RUN && boss_art()==id);
}
static void phase(int turn,int late){
 world.volley=turn;
 if(world.judgment)world.phase=449+late;
 else g.m[0].hp=g.boss_hp/2+1-late;
 start_warning();
 assert(world.cast.count && world.cast.count<=5 && world.cast.second==late);
 assert(g.warning>=18 && g.warning<=20 && in_warning());
}
// Test danger footprints, not labels, effect colours or attack IDs.
static bool different(const LegendCast *a,const LegendCast *b){
 for(int y=-70;y<=70;y++)for(int x=-78;x<=78;x++)
  if(legend_hits(a,x,y)!=legend_hits(b,x,y))return true;
 return false;
}
static void unique(void){
 LegendCast first[31][2];
 for(int id=0;id<=RUINS;id++){
  setup(id);
  for(int late=0;late<2;late++){
   phase(0,late);first[id][late]=world.cast;
   assert(world.cast.id==id);
   int calls=sounds;
   volume=0;hit_feedback(false,false);assert(sounds==calls);
   volume=50;hit_feedback(false,false);assert(sounds==calls+1);
   for(int j=0;j<id;j++){
    if(!different(&first[id][late],&first[j][late]))
     fprintf(stderr,"same footprint %d %d phase %d\n",id,j,late);
    assert(different(&first[id][late],&first[j][late]));
    assert(strcmp(signatures[id].move,signatures[j].move));
   }
   for(int turn=0;turn<6;turn++){
    phase(turn,late);
    LegendCast saved=world.cast;
    if(turn==1 && !different(&first[id][late],&saved)){
     fprintf(stderr,"Repeated cast id=%d phase=%d\n",id,late);
     assert(false);
    }
    int count=g.warning;
    g.mode=PAUSE;tick(0);assert(count==g.warning);g.mode=RUN;
    g.m[0].hp=1;world.phase+=100;
    assert(!memcmp(&saved,&world.cast,sizeof saved) && in_warning());
    for(int rotation=-1;rotation<=1;rotation++){
     view_turn=rotation;
     draw(NULL,&ctx);
    }
    view_turn=0;
   }
  }
  assert(different(&first[id][0],&first[id][1]));
 }
 puts("31 distinct opening footprints in both phases, 31 phase changes, 3 screen orientations");
}
// Exercise the actual swept movement in both orders, including clipped steps.
// 20px on either axis costs two taps or a five-tick hold on either layout.
static bool dodge(int x,int y){
 static const int8_t dirs[][2]={{0,-1},{0,1},{-1,0},{1,0},{1,1},{-1,1},{-1,-1},{1,-1}};
 for(int d=0;d<8;d++){
  int dx=dirs[d][0]*20,dy=dirs[d][1]*20;
  for(int order=0;order<1+(d>=4);order++){
   g.x=x;g.y=y;
   if(order)move_hero(0,dy);
   move_hero(dx,order?0:dy);
   if(!in_warning())return true;
  }
 }
 return false;
}
static void escape_test(void){
 int total=0,miss=0,reduced=0;
 for(int id=0;id<=RUINS;id++){
  setup(id);
  for(int late=0;late<2;late++)for(int turn=0;turn<(id==RUINS?6:2);turn++){
   LegendCast full;compose_cast(&full,id,turn,late);
   for(int y=-LIMIT_Y;y<=LIMIT_Y;y++)for(int x=-LIMIT_X;x<=LIMIT_X;x++){
    if(blocked(x,y))continue;
    g.x=x;g.y=y;phase(turn,late);
    total++;reduced+=world.cast.count!=full.count;
    if(!dodge(x,y) && ++miss<6)fprintf(stderr,"No dodge id %d turn %d late %d x=%d y=%d\n",id,turn,late,x,y);
   }
  }
 }
 printf("%d positions and casts tested, %d adjusted for obstacles, %d unreachable\n",total,reduced,miss);
 assert(!miss);
}
static void effects(void){
 int total=0;
 for(int fx=0;fx<=L_ZAP;fx++){
  const uint8_t *pal;
  int count=fx==L_ZAP?5:fx>=L_FIRE && fx<=L_LEAF?4:7;
  for(int n=0;n<count;n++){
   const uint8_t *frame=legend_frame(fx,n,&pal);
   assert(frame && !pal[0]);int visible=0;
   for(int i=0;i<256;i++){
    int j=(frame[i/2]>>(i%2?0:4))&15;
    if(j){visible++;assert(pal[j]>=192);}
   }
   assert(visible>=5);total++;
   int before=reads[RESOURCE_ID_LEGEND_FX];
   assert(frame==legend_frame(fx,n,&pal) && before==reads[RESOURCE_ID_LEGEND_FX]);
  }
 }
 assert(total==38);
 puts("38 visible frames from 7 sheets and single-frame cache passed");
}
static void transitions(void){
 for(int id=0;id<=RUINS;id++){
  setup(id);phase(0,0);
  LegendCast saved=world.cast;
  if(id<TYPE_BASE){
   enter_rift(3);assert(!world.cast.count && !g.warning);
   phase(0,1);leave_rift(true);
   assert(g.warning && !memcmp(&world.cast,&saved,sizeof saved));
  }
  reset_boss();assert(!g.warning && !world.cast.count);
 }
 begin_run(3,(Plan){QUICK,0,0,0},0);
 boss_at(100);start_warning();assert(!world.cast.count);
 enter_rift(17);start_warning();assert(world.cast.id==29 && world.cast.count);
 leave_rift(true);assert(!world.cast.count);
 begin_run(3,(Plan){CAVE,0,0,0},0);
 for(int f=1;f<=35;f++){g.wave=f*3;boss_at(100);start_warning();assert(!world.cast.count);}
 begin_run(3,(Plan){CLASSIC,0,0,0},0);
 boss_at(100);g.x=99;g.y=39;start_warning();
 assert(cross_panel(1,0) && g.hazard_x==-101 && in_warning());
 move_hero(20,0);assert(!in_warning());
 for(int guard=0;guard<=1;guard++){
  setup(12);g.m[0].y=-65;g.guard=guard*8;start_warning();
  g.warning=1;int hp=g.hp;tick(0);
  assert(!g.warning && world.cast.flash==7 && g.hp==hp-(guard?0:4));
  for(int n=0;n<7;n++){draw(NULL,&ctx);tick(0);}
  assert(!world.cast.flash && g.hp==hp-(guard?0:4));
 }
 puts("Rift suspend/resume, nonlegendary fights, panel crossings, guard and impact expiry passed");
}
static void boss_balance(void){
 int casts=0;
 for(int id=0;id<=RUINS;id++)for(int hard=0;hard<4;hard++)for(int second=0;second<2;second++){
  setup(id);world.hard=hard;phase(0,second);g.guard=0;
  // Change phases after locking the warning. Damage belongs to the cast.
  if(id!=RUINS)g.m[0].hp=second?g.boss_hp:1;
  else world.phase=second?5:460;
  int hp=g.hp;
  g.m[0].x=0;g.m[0].y=-60;g.warning=1;tick(0);
  assert(hp-g.hp==4+second+(hard>=2) && g.guard==10);
  // The simulated HP drop also crosses the first Rift reward threshold.
  if(world.mode==RIFT && !second)assert(g.mode==BOOST && g.level==2);
  else assert(g.mode==RUN);
  casts++;
 }
 for(int h=0;h<4;h++){
  begin_run(3,(Plan){RIFT,0,0,h},0);
  // A single large hit crosses three thresholds. None of the earned
  // choices disappear, and the timer only advances during active play.
  hit(0,g.boss_hp*3/4);collect();
  assert(g.level==2 && g.mode==BOOST);
  for(int level=3;level<=4;level++){
   choose(2);g.mode=PAUSE;tick(0);assert(g.level_wait==40);g.mode=RUN;
   for(int t=1;t<40;t++){collect();assert(g.level==level-1 && g.mode==RUN);}
   collect();assert(g.mode==BOOST && g.level==level);
  }
  choose(2);g.m[0].x=g.x;g.m[0].y=g.y;g.level_wait=0;
  hit(0,g.boss_hp);collect();assert(g.mode==RUN && g.level==4);
  tide();assert(g.mode==WON);
  begin_run(3,(Plan){MEGA,0,0,h},0);g.ticks=15000;boss_at(300);
  g.m[0].hp=1;start_warning();
  assert(boss_damage(true)<g.maxhp && boss_damage(false)<g.maxhp);
  begin_run(3,(Plan){CAVE,0,0,h},0);g.wave=150;boss_at(400);
  g.m[0].hp=1;start_warning();
  assert(boss_damage(true)<g.maxhp && boss_damage(false)<g.maxhp);
 }
 printf("%d locked boss strikes, burst rewards, point-blank wins and full-health protection passed.\n",casts);
}
int main(int argc,char **argv){
 cx=100;cy=114;
 unique();effects();transitions();boss_balance();
 if(argc==1)escape_test();
 return 0;
}
