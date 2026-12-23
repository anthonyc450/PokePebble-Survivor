#define main watch_main
#include "../src/c/reefguard.c"
#undef main

static void key(int id){press(id,NULL);}
static void tilt(int x,int y,int z,bool vibration,int n){
 AccelData a={x,y,z,vibration};
 while(n-->0)read_tilt(&a,1);
}
static void verify_pixels(int turn){
 static uint8_t source[200][200];
 for(int y=0;y<200;y++)for(int x=0;x<200;x++)
  source[y][x]=framebuffer[y][x]=(uint8_t)(x*43+y*61);
 rotate_pixels(&framebuffer[0][0],200,turn);
 for(int y=0;y<200;y++)for(int x=0;x<200;x++){
  int u=turn>0?199-y:y,v=turn>0?x:199-x;
  assert(framebuffer[v+14][u]==source[y][x]);
 }
}
static void verify_launch(void){
 restore_wear();
 assert(!off_wrist && !view_turn && !accel_refs);
 persist_write_int(ROTATION_KEY,0);
 restore_wear();
 assert(turn_lock==AUTO_TURN);
 g=(Game){.mode=PICK};
 key(BUTTON_ID_SELECT);key(BUTTON_ID_SELECT);key(BUTTON_ID_DOWN);
 assert(wear_prompt && wear_choice);
 select_hold(BUTTON_ID_SELECT,NULL);
 assert(wear_lock==1 && !view_turn && wear_prompt);
 key(BUTTON_ID_BACK);key(BUTTON_ID_SELECT);
 assert(!wear_choice && wear_lock==AUTO_TURN);
 key(BUTTON_ID_DOWN);key(BUTTON_ID_SELECT);
 assert(view_turn==1 && tilt_active);
 tilt(0,0,-1000,false,20);assert(view_turn==1);
 tilt(0,980,0,false,20);assert(view_turn==1);
 tilt(290,20,-950,false,4);assert(view_turn==-1);
 remember_wear();set_wear(false);restore_wear();
 assert(view_turn==-1 && tilt_active && off_wrist);
 key(BUTTON_ID_BACK);key(BUTTON_ID_SELECT);
 assert(wear_choice && wear_prompt);
 select_hold(BUTTON_ID_SELECT,NULL);select_hold(BUTTON_ID_SELECT,NULL);
 assert(wear_lock==-1);key(BUTTON_ID_SELECT);
 assert(!tilt_active && view_turn==-1 && off_wrist);
 set_wear(false);restore_wear();
 tilt(-1000,0,0,false,10);assert(view_turn==-1 && !accel_refs);
 key(BUTTON_ID_BACK);key(BUTTON_ID_SELECT);
 select_hold(BUTTON_ID_SELECT,NULL);
 assert(wear_lock==AUTO_TURN);
 select_hold(BUTTON_ID_SELECT,NULL);key(BUTTON_ID_SELECT);
 assert(view_turn==1 && turn_lock==1 && !accel_refs);
 apply_wear(false,AUTO_TURN);restore_wear();
 assert(!off_wrist && !view_turn && !accel_refs);
 toggle_rotation();assert(turn_lock==1 && !view_turn);
 toggle_rotation();assert(turn_lock==AUTO_TURN && !view_turn);
 puts("First launch, stale upright lock, flat start, shallow tilt, manual choices, cancel and relaunch passed");
}
static void verify_sideways(GContext *ctx){
 g=(Game){.mode=PICK};plan=(Plan){.mode=QUICK};
 int wrist=layout;
 assert(wrist==3 && !off_wrist && !persist_exists(OFF_LAYOUT_KEY));
 restore_layouts();
 assert(selected_layout(false)==wrist && selected_layout(true)==SIDEWAYS);
 key(BUTTON_ID_SELECT);key(BUTTON_ID_SELECT);key(BUTTON_ID_DOWN);
 assert(wear_prompt && wear_choice && selected_layout(true)==SIDEWAYS);
 hold(BUTTON_ID_UP,NULL);release(BUTTON_ID_UP,NULL);
 assert(layout_menu && layout_choice==SIDEWAYS && layout_count()==5);
 draw(NULL,ctx);key(BUTTON_ID_BACK);
 assert(wear_prompt && !layout_menu && off_layout==SIDEWAYS && !persist_exists(OFF_LAYOUT_KEY));
 hold(BUTTON_ID_DOWN,NULL);release(BUTTON_ID_DOWN,NULL);
 key(BUTTON_ID_DOWN);assert(layout_choice==0);
 key(BUTTON_ID_UP);key(BUTTON_ID_SELECT);
 assert(wear_prompt && !layout_menu && off_layout==SIDEWAYS && layout==wrist);
 layout=0;off_layout=-1;restore_layouts();
 assert(layout==wrist && off_layout==SIDEWAYS);
 key(BUTTON_ID_SELECT);
 assert(view_turn==1 && off_wrist && selected_layout(true)==SIDEWAYS);
 while(g.mode==SETUP)key(BUTTON_ID_SELECT);
 assert(g.mode==RUN && timer);app_timer_cancel(timer);timer=NULL;
 for(int turn=-1;turn<=1;turn+=2){
  tilt(-turn*300,0,-950,false,4);assert(view_turn==turn);
  for(int dir=-1;dir<=1;dir+=2){
   int b=dir*turn<0?BUTTON_ID_UP:BUTTON_ID_DOWN;
   begin_run(0,(Plan){QUICK,0,0,0},0);
   key(b);assert(g.x==10*dir && g.y==0);
   g.x=0;hold(b,NULL);assert(g.x==0 && g.y==4*dir);
   step(NULL);assert(g.x==0 && g.y==8*dir);
   GContext ctx={0};draw(NULL,&ctx);
   release(b,NULL);assert(!up && !down);
   app_timer_cancel(timer);timer=NULL;
  }
  key(BUTTON_ID_SELECT);assert(g.mode==MOVES);
  key(BUTTON_ID_SELECT);assert(g.mode==RUN);
  key(BUTTON_ID_BACK);assert(g.mode==PAUSE);
  key(BUTTON_ID_UP);assert(settings);
  hold(BUTTON_ID_UP,NULL);release(BUTTON_ID_UP,NULL);
  assert(layout_menu && layout_choice==SIDEWAYS);
  key(BUTTON_ID_BACK);key(BUTTON_ID_BACK);key(BUTTON_ID_SELECT);
  assert(g.mode==RUN && timer);app_timer_cancel(timer);timer=NULL;
 }
 apply_wear(false,AUTO_TURN);
 assert(!view_turn && !accel_refs && selected_layout(false)==wrist && layout_count()==4);
 persist_write_int(OFF_LAYOUT_KEY,CLASSIC_LAYOUT);restore_layouts();
 assert(selected_layout(false)==wrist && selected_layout(true)==CLASSIC_LAYOUT);
 persist_write_int(LAYOUT_KEY,SIDEWAYS);persist_write_int(OFF_LAYOUT_KEY,LAYOUT_COUNT);
 restore_layouts();
 assert(selected_layout(false)==CLASSIC_LAYOUT && selected_layout(true)==SIDEWAYS);
 puts("Sideways controls passed in both grips, including continuous holds, release, pause, moves and separate saves");
}
int main(void){
 cx=100;cy=114;
 GContext ctx={0};
 restore_layouts();
 assert(selected_layout(false)==CLASSIC_LAYOUT && selected_layout(true)==SIDEWAYS);
 verify_launch();
 for(int mode=0;mode<MODES;mode++)for(int worn=0;worn<2;worn++){
  g=(Game){.mode=PICK};plan=(Plan){.mode=mode};
  key(BUTTON_ID_SELECT);key(BUTTON_ID_SELECT);
  assert(wear_prompt && row==0);
  key(BUTTON_ID_BACK);assert(!wear_prompt && row==0);
  key(BUTTON_ID_SELECT);
  if(wear_choice==worn)key(BUTTON_ID_DOWN);
  key(BUTTON_ID_SELECT);
  assert(tilt_active==!worn && accel_refs==!worn);
  assert(view_turn==(worn?0:1));
  assert(selected_layout(off_wrist)==(worn?CLASSIC_LAYOUT:SIDEWAYS));
  while(g.mode==SETUP)key(BUTTON_ID_SELECT);
  assert(g.mode==RUN && world.mode==mode);
  // Rifts start at y=55. Exercise each layout from the same clear tile.
  g.x=0;g.y=0;
  key(BUTTON_ID_UP);assert(g.x==(worn?0:-10) && g.y==(worn?-10:0));
  key(BUTTON_ID_DOWN);assert(!g.x && !g.y);
  hold(BUTTON_ID_UP,NULL);release(BUTTON_ID_UP,NULL);
  assert(g.x==(worn?-4:0) && g.y==(worn?0:-4));
  hold(BUTTON_ID_DOWN,NULL);release(BUTTON_ID_DOWN,NULL);
  assert(!g.x && !g.y);
  if(worn){
   tilt(980,0,0,false,10);assert(view_turn==0);
  }else{
   tilt(980,10,0,false,3);assert(view_turn==1);
   tilt(0,0,-1000,false,8);assert(view_turn==1);
   tilt(980,0,0,true,10);assert(view_turn==1);
   tilt(185,0,970,false,6);assert(view_turn==1);
   tilt(980,10,0,false,4);assert(view_turn==-1);
   tilt(-980,0,0,false,5);assert(view_turn==1);
   Game before=g;World original=world;
   draw(NULL,&ctx);
   assert(cy==114 && !memcmp(&before,&g,sizeof g) && !memcmp(&original,&world,sizeof world));
   tilt(550,600,500,false,10);assert(view_turn==1);
   tilt(0,0,-1000,false,10);assert(view_turn==1);
   key(BUTTON_ID_BACK);key(BUTTON_ID_UP);
   assert(settings);bool motor=vibration;
   select_hold(BUTTON_ID_SELECT,NULL);
   assert(turn_lock==1 && !accel_refs && motor==vibration);
   tilt(960,0,0,false,6);assert(view_turn==1);
   select_hold(BUTTON_ID_SELECT,NULL);
   assert(accel_refs==1 && turn_lock==AUTO_TURN);
   tilt(960,0,0,false,6);assert(view_turn==-1);
   key(BUTTON_ID_BACK);key(BUTTON_ID_SELECT);
   assert(g.mode==RUN);draw(NULL,&ctx);
   g.x=0;g.y=0;
   key(BUTTON_ID_UP);assert(g.x==10);
   key(BUTTON_ID_DOWN);assert(g.x==0);
   hold(BUTTON_ID_UP,NULL);release(BUTTON_ID_UP,NULL);assert(g.y==4);
   hold(BUTTON_ID_DOWN,NULL);release(BUTTON_ID_DOWN,NULL);assert(g.y==0);
   tilt(0,-950,0,false,5);assert(view_turn==-1);
  }
  key(BUTTON_ID_BACK);key(BUTTON_ID_BACK);
 }
 verify_pixels(-1);verify_pixels(1);
 assert(!accel_refs);
 puts("13 modes, both wear choices, stable tilt, lock, sensor shutdown, controls and 80000 pixels passed");
 assert(layout==0);
 const int dx[4][4]={{0,0,-4,4},{-10,10,0,0},{0,0,4,-4},{10,-10,0,0}};
 const int dy[4][4]={{-10,10,0,0},{0,0,-4,4},{-10,10,0,0},{0,0,-4,4}};
 for(int k=0;k<4;k++){
  settings=true;int last=layout,v=volume;
  hold(BUTTON_ID_DOWN,NULL);release(BUTTON_ID_DOWN,NULL);
  assert(layout_menu && layout_choice==last && v==volume);
  key(BUTTON_ID_UP);key(BUTTON_ID_BACK);
  assert(!layout_menu && settings && last==layout);
  hold(BUTTON_ID_UP,NULL);release(BUTTON_ID_UP,NULL);
  while(layout_choice!=k)key(BUTTON_ID_DOWN);
  draw(NULL,&ctx);key(BUTTON_ID_SELECT);
  assert(layout==k && settings && !layout_menu);key(BUTTON_ID_BACK);
  for(int view=-1;view<=1;view++)for(int i=0;i<4;i++){
   view_turn=view;begin_run(0,(Plan){QUICK,0,0,0},0);
   int button=i%2?BUTTON_ID_DOWN:BUTTON_ID_UP;
   if(i<2)key(button);else hold(button,NULL);
   assert(g.x==dx[k][i] && g.y==dy[k][i]);
   if(i>=2){
    step(NULL);release(button,NULL);
    GContext ctx={0};draw(NULL,&ctx);
    assert(g.x==2*dx[k][i] && g.y==2*dy[k][i]);
    app_timer_cancel(timer);timer=NULL;
   }
   assert(!down && !up);
  }
  g.mode=PICK;g.choice=0;key(BUTTON_ID_DOWN);assert(g.choice==1);
 }
 puts("Four layouts, three display orientations, tap, hold, release, save, cancel and menu keys passed");
 verify_sideways(&ctx);
}
