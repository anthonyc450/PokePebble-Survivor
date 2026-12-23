#define main watch_main
#include "../src/c/reefguard.c"
#undef main
static GContext ctx;
static int draws,wins,losses,rounds,casts,levels,damage,pauses,travel,invalid;
static unsigned maps,attacks,partners;
static int enemy_casts,warnings;
static unsigned elements;
static void render(void){
 assert(g.hero>=0 && g.hero<4 && world.map>=0 && world.map<31);
 assert(g.partner>=0 && g.partner<PARTNERS && g.hero==partner_move(g.partner));
 maps|=1u<<world.map;partners|=1u<<g.partner;
 draw(NULL,&ctx);draws++;
 ctx.hash=ctx.hash*33u+framebuffer[draws%228][draws%200];
}
static void advance_timer(void){
 void (*cb)(void*)=handle.cb;
 assert(cb && timer==&handle);handle.cb=NULL;cb(NULL);
}
static void tap(int key){press(key,NULL);render();}
static void start_round(int mode){
 int n=rounds++;
 if(g.mode==LOST || g.mode==WON)tap(BUTTON_ID_SELECT);
 assert(g.mode==PICK && !timer);
 g.choice=(n+mode*2)%PARTNERS;
 plan=(Plan){mode,(n+mode)%13,(n*5+mode)%18,n%4};
 tap(BUTTON_ID_SELECT);
 tap(BUTTON_ID_SELECT);
 assert(wear_prompt);
 if(!wear_choice)tap(BUTTON_ID_DOWN);
 while(g.mode==SETUP)tap(BUTTON_ID_SELECT);
 assert(off_wrist && tilt_active && sideways(view_turn));
 assert(g.mode==RUN && world.mode==mode && handle.cb==step);
 assert(g.special.selected==SPECIAL_COUNT);
}
static void upgrade(void){
 int choice=0;
 int frames=evolution_frame?EVOLUTION_FRAMES:12;
 for(int f=0;f<frames;f++){advance_timer();render();}
 assert(g.mode==BOOST && !timer && g.offer_count>=1 && g.offer_count<=3);
 for(int j=0;j<g.offer_count;j++){
  int id=g.offers[j];
  assert(id>=0 && id<CARDS && g.rank[id]<MAX_RANK);
  if(id<HEALTH && !g.rank[id] && g.used<SLOTS)choice=j;
  if(id>=BOON_BASE && (g.level<=3 || (g.level+rounds)%3==0))choice=j;
  if(id==HEALTH && g.hp<4){choice=j;break;}
 }
 for(int j=0;j<choice;j++)tap(BUTTON_ID_DOWN);
 int id=g.offers[g.choice],old=g.rank[id];
 tap(BUTTON_ID_SELECT);
 assert(boon_open && !timer && g.mode==BOOST && g.rank[id]==old);
 tap(BUTTON_ID_DOWN);tap(BUTTON_ID_UP);
 assert(boon_open && g.choice==choice);
 tap(BUTTON_ID_BACK);assert(!boon_open && g.mode==BOOST && g.rank[id]==old);
 tap(BUTTON_ID_SELECT);tap(BUTTON_ID_SELECT);
 assert(g.rank[id]==old+1 && g.mode==RUN);levels++;
}
static void exercise(int mode,int n){
 if(n%1200==100 || n%1200==180 || n%1200==260){
  int pose=n%1200;
  AccelData sample={.x=pose==100?950:pose==180?-950:0,.y=pose==260?950:0};
  for(int k=0;k<5;k++)read_tilt(&sample,1);
  assert(view_turn==(pose==100?-1:1));
 }
 if(g.mode==BOOST)upgrade();
 if(g.mode==WON || g.mode==LOST){
  if(g.mode==WON)wins++;else losses++;
  start_round(mode);
 }
 if(n%503==15){
  tap(BUTTON_ID_BACK);assert(g.mode==PAUSE && !timer);
  tap(BUTTON_ID_UP);assert(settings);
  tap(BUTTON_ID_SELECT);
  tap((n/503)%2?BUTTON_ID_UP:BUTTON_ID_DOWN);
  int previous_layout=selected_layout(true);
  hold(BUTTON_ID_UP,NULL);release(BUTTON_ID_UP,NULL);
  assert(layout_menu && layout_choice==previous_layout);
  tap(BUTTON_ID_DOWN);assert(selected_layout(true)==previous_layout);
  tap(BUTTON_ID_SELECT);
  assert(off_layout==(previous_layout+1)%LAYOUT_COUNT && settings && !layout_menu && layout==0);
  tap(BUTTON_ID_BACK);tap(BUTTON_ID_SELECT);
  assert(!settings && g.mode==RUN);pauses++;
 }
 if(n%287==7){
  tap(BUTTON_ID_SELECT);assert(g.mode==MOVES && !timer);
  tap(BUTTON_ID_BACK);
 }
 if(!g.special.cool && (n%19==4 || g.ticks==2)){
  select_hold(BUTTON_ID_SELECT,NULL);render();
  if(g.mode==SPECIAL){
   assert(has_special(special_cursor) && !timer);
   for(int j=0;j<(n/19)%5;j++)tap(BUTTON_ID_DOWN);
   assert(has_special(special_cursor));
   int id=special_cursor;
   tap(n%13?BUTTON_ID_SELECT:BUTTON_ID_BACK);
   if(g.special.cool){attacks|=1u<<id;casts++;}
  }else assert(!has_special(g.special.selected));
 }
 if(g.mode==WON)return;
 assert(g.mode==RUN && timer && handle.cb==step);
 if(n%43==0 || (!up && !down && n%7==0)){
  release(BUTTON_ID_UP,NULL);release(BUTTON_ID_DOWN,NULL);
  if(n%3)hold(((n/43+rounds)%4)<2?BUTTON_ID_UP:BUTTON_ID_DOWN,NULL);
 }
 if(n%9==2)tap((n/36)%2?BUTTON_ID_UP:BUTTON_ID_DOWN);
 int hp=g.hp,x=world.col,y=world.row;
 int audio=sounds,vib=singles+doubles;
 advance_timer();render();
 if(g.shot_in.travel==1){
  assert(g.shot_in.element<18 && !g.shot_in.charge);
  enemy_casts++;elements|=1u<<g.shot_in.element;
 }
 if(g.warning && g.warning==world.windup)warnings++;
 if(g.hp<hp)damage++;
 if(!volume)assert(audio==sounds);
 if(!vibration)assert(vib==singles+doubles);
 if(world.col!=x||world.row!=y)travel++;
 if(g.mode==RUN && (!on_screen(g.x,g.y)||blocked(g.x,g.y)||g.hp<1||g.hp>g.maxhp)){
  if(invalid++<4)printf("INVALID tick=%d hp=%d pos=%d,%d map=%d panel=%d,%d\n",n,g.hp,g.x,g.y,world.map,world.col,world.row);
 }
 assert(g.used>=1 && g.used<=SLOTS && g.special.cool<=RECHARGE);
 for(int i=0;i<g.used;i++)assert(g.slots[i]>=0 && g.slots[i]<HEALTH && g.rank[g.slots[i]]);
 if(g.special.ttl)assert(has_special(g.special.selected));
}
static long long monotonic_ms(void){
 struct timespec t;clock_gettime(CLOCK_MONOTONIC,&t);
 return (long long)t.tv_sec*1000+t.tv_nsec/1000000;
}
int main(int argc,char **argv){
 assert(argc==4);
 int mode=atoi(argv[1]),total=atoi(argv[2]),interval=atoi(argv[3]);
 assert(mode>=0 && mode<MODES);
 setbuf(stdout,NULL);srand(920+mode);cx=100;cy=114;
 long long start_ms=monotonic_ms();
 printf("START mode=%s epoch=%ld ticks=%d interval_ms=%d\n",modes[mode],(long)time(NULL),total,interval);
 start_round(mode);
 for(int n=1;n<=total;n++){
  long long wait=start_ms+(long long)n*interval-monotonic_ms();
  if(wait>0)usleep(wait*1000);
  exercise(mode,n);
  if(n%600==0 || n==total)printf("%s mode=%d ticks=%d ms=%lld draws=%d runs=%d won=%d lost=%d levels=%d casts=%d attacks=%04x maps=%08x partners=%x hurt=%d audio=%d single=%d double=%d pause=%d panels=%d assets=%d invalid=%d hash=%08x shots=%d elements=%u warnings=%d\n",
   n==total?"END":"CHECK",mode,n,monotonic_ms()-start_ms,draws,rounds,wins,losses,levels,casts,attacks,maps,partners,damage,sounds,singles,doubles,pauses,travel,reads[2],invalid,ctx.hash,enemy_casts,elements,warnings);
 }
 return invalid?2:0;
}
