"""Optional isolated test variants. Alter the staged bench only, never release code."""
def variant(tag,tmp,src):
 assert tag in {'control','blit','cache','both','pressure','density','density_blit','cache32','cache96'}
 assert tmp.name=='bench' and tmp.parent.name==tag and tmp.parent.parent.name.startswith('pps-bench-410-')
 def sub(a,b):
  nonlocal src
  assert src.count(a)==1,a
  src=src.replace(a,b)
 # Keep all five arms on the same reproducible tick schedule.
 sub('if(dt>=1802000){','if(g.ticks>=1200){')
 sub('if(g.ticks%600==0){','if(g.ticks%400==0){')
 sub('int pose=g.ticks/600%3;','int pose=g.ticks/400%3;')
 # Compare each rendered pixel stream at 100-frame boundaries, after timing.
 sub('static void stress_draw(','''static uint32_t pixels=2166136261u;
static int recorded;
static void fingerprint(GContext *c){
 GBitmap *buffer=graphics_capture_frame_buffer(c);
 if(!buffer){errors++;return;}
 if(gbitmap_get_format(buffer)!=GBitmapFormat8Bit){errors++;graphics_release_frame_buffer(c,buffer);return;}
 uint8_t *data=gbitmap_get_data(buffer);
 int stride=gbitmap_get_bytes_per_row(buffer);
 for(int y=0;y<228;y++)for(int x=0;x<200;x++)pixels=(pixels^data[y*stride+x])*16777619u;
 graphics_release_frame_buffer(c,buffer);
 recorded++;
}
static void stress_draw(''')
 sub('last_m=g.ticks;', 'last_m=g.ticks;fingerprint(c);')
 sub('int dt=(ms_now()', '''APP_LOG(APP_LOG_LEVEL_INFO,"IMAGE %d %d %u",g.ticks,recorded,(unsigned)pixels);
  int dt=(ms_now()''')
 if tag=='pressure':
  sub('static void stress_draw(','''static uint8_t *hold_memory;
static int reserve;
static void stress_draw(''')
  sub('low_start=(int)heap_bytes_free();','''reserve=(int)heap_bytes_free()-4096;
 hold_memory=malloc(reserve);
 if(!hold_memory){errors++;APP_LOG(APP_LOG_LEVEL_ERROR,"Allocation failed");}
 else memset(hold_memory,0x55,reserve);
 low_start=(int)heap_bytes_free();''')
  sub('APP_LOG(APP_LOG_LEVEL_INFO,"FINISH','''if(hold_memory){
    for(int b=0;b<reserve;b++)if(hold_memory[b]!=0x55)errors++;
    free(hold_memory);
    APP_LOG(APP_LOG_LEVEL_INFO,"RELEASE %d %d",reserve,(int)heap_bytes_free());
   }
   APP_LOG(APP_LOG_LEVEL_INFO,"FINISH''')
 if tag in ('cache','both','cache32','cache96'):
  h=tmp/'src/c/direction.h'
  old=h.read_text()
  default=next(n for n in (12,96) if old.count(f'#define FRAME_SLOTS {n}')==1)
  slots={'cache32':32,'cache96':96}.get(tag,64)
  h.write_text(old.replace(f'#define FRAME_SLOTS {default}',f'#define FRAME_SLOTS {slots}'))
 if tag in ('blit','both','density_blit'):
  # Capture only while rendering enemy and partner pixels. All SDK drawing
  # of text, effects, background, bars and rotation stays as in 4.1.
  sub('static void box(GContext *c,int x,int y,int w,int h,GColor col){','''static GBitmap *surface;
static uint8_t *screen_data;
static int bytes_per_row;
static void enter_pixels(GContext *c){
 surface=graphics_capture_frame_buffer(c);
 if(!surface)return;
 if(gbitmap_get_format(surface)!=GBitmapFormat8Bit||
    gbitmap_get_bounds(surface).size.w!=200||gbitmap_get_bounds(surface).size.h!=228){
  graphics_release_frame_buffer(c,surface);surface=NULL;return;
 }
 screen_data=gbitmap_get_data(surface);
 bytes_per_row=gbitmap_get_bytes_per_row(surface);
}
static void leave_pixels(GContext *c){
 if(surface)graphics_release_frame_buffer(c,surface);
 surface=NULL;screen_data=NULL;
}
static void box(GContext *c,int x,int y,int w,int h,GColor col){
 if(screen_data){
  int a=x+cx,b=y+cy;
  if((unsigned)a<200 && (unsigned)b<228)screen_data[bytes_per_row*b+a]=col.argb;
  return;
 }''')
  sub('for(int i=0;i<COUNT;i++)if(g.m[i].hp)\n#ifdef PBL_PLATFORM_EMERY\n  enemy_sprite(c,i);','enter_pixels(c);\n for(int i=0;i<COUNT;i++)if(g.m[i].hp)\n#ifdef PBL_PLATFORM_EMERY\n  enemy_sprite(c,i);')
  sub('GPoint p=GPoint(cx+g.x,cy+g.y);\n draw_effects(c);','leave_pixels(c);\n GPoint p=GPoint(cx+g.x,cy+g.y);\n draw_effects(c);')
  sub('if(!phasing)draw_partner(c);','if(!phasing){enter_pixels(c);draw_partner(c);leave_pixels(c);}')
 if tag in ('density','density_blit'):
  # Only vary the displayed opponent count. AI, drops and projectiles stay
  # at capacity. Repeat the same pair of special attacks in every group.
  sub('if(g.ticks>=1200){','if(g.ticks>=2100){')
  sub('if(g.ticks%400==0){','if(g.ticks%700==0){')
  sub('int pose=g.ticks/400%3;','int pose=g.ticks/700%3;')
  sub('int id=(tick/50)%SPECIAL_COUNT;', 'int id=(tick/50)%2;')
  sub('  enemy_sprite(c,i);','  if(i<4*(((g.ticks-1)/100)%7))enemy_sprite(c,i);')
  sub('int dt=(ms_now()', '''BatteryChargeState state=battery_state_service_peek();
  APP_LOG(APP_LOG_LEVEL_INFO,"GROUP %d %d %d %d",g.ticks,4*(((g.ticks-1)/100)%7),view_turn,(int)state.charge_percent);
  int dt=(ms_now()''')
 return src
