#define main watch_main
#include "../src/c/reefguard.c"
#undef main

// Require every original sheet to appear via the move's live renderer.
static int visible(void){
 for(int y=0;y<228;y++)for(int x=0;x<200;x++)if(framebuffer[y][x])return 1;
 return 0;
}
int main(void){
 GContext ctx={0};
 cx=100;cy=114;
 for(int id=VENOSHOCK;id<SPECIAL_COUNT;id++){
  begin_run(0,(Plan){QUICK,0,0,0},0);
  g.rank[BOON_BASE+id]=1;g.special.selected=id;
  memset(framebuffer,0,sizeof framebuffer);
  move_icon(&ctx,id,0,0);assert(visible());
  for(int j=1;j<=5;j++){
   g.max_enemy[j]=500;
   // Leave a clear horizontal path for the complete Rollout and throw.
   g.m[j]=(Mob){15+j*9,(j-1)*6,500};
  }
  assert(fire_special(id));
  int frames=0;
  while(g.special.ttl){
   memset(framebuffer,0,sizeof framebuffer);
   draw_pack(&ctx);
   frames+=visible();
   special_tick();
  }
  assert(frames>=3);
  printf("%s %d visible frames\n",special_names[id],frames);
 }
 for(int n=0;n<45;n++)if(!(special_records&(UINT64_C(1)<<n)))
  fprintf(stderr,"Missing record %d\n",n);
 assert(special_records==((UINT64_C(1)<<45)-1));
 puts("All 12 icons and 33 frames reached by live move rendering.");
 for(int id=0;id<CARDS;id++)for(int r=0;r<MAX_RANK;r++){
  begin_run(id==0?1:0,(Plan){QUICK,0,0,0},0);
  g.mode=BOOST;boon_open=false;
  g.rank[id]=r;g.offers[0]=id;g.offers[1]=id==POWER?HEALTH:POWER;
  g.offer_count=2;g.choice=0;level_frame=0;
  timer=app_timer_register(90,animate_level,NULL);
  Game before=g;
  press(BUTTON_ID_SELECT,NULL);draw(NULL,&ctx);
  assert(boon_open && !timer && g.mode==BOOST && !memcmp(&before,&g,sizeof g));
  press(BUTTON_ID_UP,NULL);draw(NULL,&ctx);assert(g.choice==1 && boon_open);
  press(BUTTON_ID_DOWN,NULL);press(BUTTON_ID_BACK,NULL);
  assert(!boon_open && !memcmp(&before,&g,sizeof g));
  press(BUTTON_ID_SELECT,NULL);
  assert(g.rank[id]==r && boon_open && g.mode==BOOST);
  press(BUTTON_ID_SELECT,NULL);
  assert(g.rank[id]==r+1 && g.mode==RUN && !boon_open && timer==&handle);
  app_timer_cancel(timer);timer=NULL;
 }
 puts("27 cards x 5 ranks, preview, comparison, cancel and confirmation passed.");
}
