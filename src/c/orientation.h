#pragma once
// A turn affects only presentation. Positions, timing, and buttons stay in
// the original logical coordinates. The native buffer doubles as workspace.
enum { ROTATION_KEY=4, WEAR_KEY=6, AUTO_TURN=2 };
static bool wear_prompt,wear_choice,off_wrist,tilt_active;
static int view_turn,turn_lock=AUTO_TURN,wear_lock,stable_samples;
static bool sideways(int turn){return turn==1 || turn==-1;}
static const char *side_name(int turn){
 return turn>0?"3 buttons on top":"3 buttons below";
}
static void read_tilt(AccelData *samples,uint32_t count){
 if(!off_wrist || turn_lock!=AUTO_TURN)return;
 for(uint32_t i=0;i<count;i++){
  int x=samples[i].x,y=samples[i].y,z=samples[i].z;
  // Off Wrist is always sideways. Only a sustained tilt toward the
  // opposite bezel can flip it. A flat or upright reading keeps the view.
  int next=x>0?-1:1;
  if(samples[i].did_vibrate || next==view_turn || abs(x)<230 ||
     abs(x)<=abs(y)+100 || abs(x)>=1400 || abs(z)>=1200){
   stable_samples=0;continue;
  }
  if(++stable_samples>=4){
   view_turn=next;stable_samples=0;layer_mark_dirty(layer);
  }
 }
}
static void set_wear(bool active){
 off_wrist=active;stable_samples=0;
 bool track=active && turn_lock==AUTO_TURN;
 // Choose a real orientation before the first frame, even with no samples.
 if(!active)view_turn=0;
 else if(!track)view_turn=turn_lock;
 else if(!sideways(view_turn))view_turn=1;
 if(track && !tilt_active){
  accel_data_service_subscribe(2,read_tilt);
  accel_service_set_sampling_rate(ACCEL_SAMPLING_10HZ);
 }else if(!track && tilt_active)accel_data_service_unsubscribe();
 tilt_active=track;
}
static void restore_wear(void){
 // 3.7 could save an upright lock (0) from Settings in Wrist Mode.
 int saved=persist_exists(ROTATION_KEY)?persist_read_int(ROTATION_KEY):AUTO_TURN;
 turn_lock=sideways(saved)?saved:AUTO_TURN;
 view_turn=persist_exists(WEAR_KEY)?persist_read_int(WEAR_KEY):0;
 set_wear(sideways(view_turn));
}
static void remember_wear(void){
 // Save on confirmation and exit only, never on each accelerometer event.
 int saved=persist_exists(WEAR_KEY)?persist_read_int(WEAR_KEY):0;
 if(saved!=view_turn)persist_write_int(WEAR_KEY,view_turn);
}
static void apply_wear(bool active,int lock){
 if(lock!=turn_lock){
  turn_lock=lock;
  persist_write_int(ROTATION_KEY,turn_lock);
 }
 set_wear(active);
 remember_wear();
}
static void toggle_rotation(void){
 apply_wear(off_wrist,turn_lock==AUTO_TURN?(view_turn?view_turn:1):AUTO_TURN);
 layer_mark_dirty(layer);
}
static void rotate_pixels(uint8_t *data,int stride,int turn){
 // Rotate a 200x200 drawing in place, using one pixel of scratch. Leave
 // both 14-pixel side strips for health and experience in sideways play.
 for(int lo=0;lo<100;lo++){
  int hi=199-lo;
  for(int i=lo;i<hi;i++){
   uint8_t *a=data+lo*stride+i,*b=data+i*stride+hi;
   uint8_t *c=data+hi*stride+199-i,*d=data+(199-i)*stride+lo;
   uint8_t tmp=*a;
   if(turn>0){*a=*d;*d=*c;*c=*b;*b=tmp;}
   else{*a=*b;*b=*c;*c=*d;*d=tmp;}
  }
 }
 memmove(data+14*stride,data,200*stride);
 for(int k=0;k<14;k++){
  memset(data+k*stride,SEA.argb,200);
  memset(data+(227-k)*stride,SEA.argb,200);
 }
 if(g.mode!=RUN)return;
 for(int side=0;side<2;side++){
  int filled=side?minval(200,200*g.xp/xp_needed()):200*g.hp/g.maxhp;
  GColor ink=side?MINT:(g.hp*3<=g.maxhp?RED:GColorInchworm);
  for(int k=3;k<=10;k++){
   int y=(turn>0)==(side==0)?k:227-k;
   uint8_t *row=data+y*stride;
   for(int j=0;j<200;j++){
    if(j%10==0 || j<3 || j>196)continue;
    row[turn>0?j:199-j]=j<filled?ink.argb:GColorDarkGray.argb;
   }
  }
 }
}
static void rotate_scene(GContext *c){
 GBitmap *image=graphics_capture_frame_buffer(c);
 if(!image)return;
 GRect r=gbitmap_get_bounds(image);
 int stride=gbitmap_get_bytes_per_row(image);
 if(r.size.w==200 && r.size.h==228 && stride>=200 && gbitmap_get_format(image)==GBitmapFormat8Bit)
  rotate_pixels(gbitmap_get_data(image),stride,view_turn);
 graphics_release_frame_buffer(c,image);
}
