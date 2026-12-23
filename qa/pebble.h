#pragma once
// Host-side Pebble calls for the soak tests. No phone, speaker or watch access.
#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#define PBL_PLATFORM_EMERY 1
#define PBL_COLOR 1
#define PBL_IF_COLOR_ELSE(a,b) a
typedef struct {uint8_t argb;} GColor;
#define GColorBlack ((GColor){192})
#define GColorWhite ((GColor){255})
#define GColorDarkGray ((GColor){213})
#define GColorLightGray ((GColor){234})
#define GColorGreen ((GColor){204})
#define GColorInchworm ((GColor){237})
#define GColorDarkGreen ((GColor){196})
#define GColorIslamicGreen ((GColor){200})
#define GColorChromeYellow ((GColor){248})
#define GColorSunsetOrange ((GColor){245})
#define GColorCobaltBlue ((GColor){199})
#define GColorVividCerulean ((GColor){203})
#define GColorElectricBlue ((GColor){223})
#define GColorMediumSpringGreen ((GColor){206})
#define GColorMelon ((GColor){250})
#define GColorOrange ((GColor){244})
#define GColorRajah ((GColor){249})
#define GColorOxfordBlue ((GColor){193})
#define GColorDukeBlue ((GColor){194})
typedef struct {int x,y;} GPoint;
typedef struct {GPoint origin;struct {int w,h;} size;} GRect;
#define GPoint(x,y) ((GPoint){(x),(y)})
#define GRect(x,y,w,h) ((GRect){{(x),(y)},{(w),(h)}})
typedef struct {GColor fill,stroke,text;unsigned hash;} GContext;
typedef int Layer,Window,ClickRecognizerRef,ButtonId;
typedef struct {int ms;void (*cb)(void*);} AppTimer;
enum {BUTTON_ID_BACK,BUTTON_ID_UP,BUTTON_ID_SELECT,BUTTON_ID_DOWN,GCornerNone,
 GTextOverflowModeTrailingEllipsis,GTextAlignmentCenter,GTextAlignmentLeft};
#define FONT_KEY_GOTHIC_14_BOLD "14"
#define FONT_KEY_GOTHIC_18_BOLD "18"
#define FONT_KEY_GOTHIC_24_BOLD "24"
#define FONT_KEY_GOTHIC_28_BOLD "28"
#define fonts_get_system_font(f) (f)
#define graphics_context_set_text_color(c,v) ((c)->text=(v))
#define graphics_context_set_stroke_color(c,v) ((c)->stroke=(v))
#define graphics_context_set_fill_color(c,v) ((c)->fill=(v))
static uint8_t framebuffer[228][200];
typedef struct {int16_t x,y,z;bool did_vibrate;} AccelData;
typedef int GBitmap;
static int fake_frame,accel_refs;
enum {ACCEL_SAMPLING_10HZ=10,GBitmapFormat8Bit=1};
#define accel_data_service_subscribe(n,fn) do{assert(!accel_refs);accel_refs++;}while(0)
#define accel_service_set_sampling_rate(n) assert((n)==10)
#define accel_data_service_unsubscribe() do{assert(accel_refs==1);accel_refs--;}while(0)
#define graphics_capture_frame_buffer(ctx) (&fake_frame)
#define gbitmap_get_bounds(im) GRect(0,0,200,228)
// The SDK exposes the complete bitmap as one byte buffer.
#define gbitmap_get_data(im) ((uint8_t *)&framebuffer)
#define gbitmap_get_bytes_per_row(im) 200
#define gbitmap_get_format(im) GBitmapFormat8Bit
#define graphics_release_frame_buffer(c,im) ((void)0)
static void graphics_fill_rect(GContext*c,GRect r,int radius,int corner){
 int x=r.origin.x,y=r.origin.y,a=x+r.size.w,b=y+r.size.h;
 x=x<0?0:x;y=y<0?0:y;a=a>200?200:a;b=b>228?228:b;
 if(a<=x||b<=y)return;
 for(int i=y;i<b;i++)memset(framebuffer[i]+x,c->fill.argb,a-x);
}
static void graphics_draw_text(GContext*c,const char*t,const char*f,GRect r,int overflow,int align,void*p){
 assert(t && f && strlen(t)<100);
 while(*t)c->hash=c->hash*33u+(unsigned char)*t++;
}
static void graphics_draw_line(GContext*c,GPoint a,GPoint b){
 c->hash=c->hash*33u+a.x+a.y+b.x+b.y+c->stroke.argb;
}
static void graphics_draw_circle(GContext*c,GPoint a,int r){assert(r>=0);c->hash=c->hash*33u+a.x+a.y+r;}
#define graphics_fill_circle graphics_draw_circle
enum {RESOURCE_ID_ENCOUNTERS,RESOURCE_ID_LEVELS,RESOURCE_ID_SPECIALS,RESOURCE_ID_SCENERY,RESOURCE_ID_ACTORS,
 RESOURCE_ID_EVOLUTIONS,RESOURCE_ID_EVO_FX,RESOURCE_ID_SMALL_ACTORS,RESOURCE_ID_SMALL_EVOLUTIONS,RESOURCE_ID_LEGEND_FX,RESOURCE_COUNT};
typedef int ResHandle;
#define resource_get_handle(x) (x)
static int reads[RESOURCE_COUNT];
static uint64_t special_records;
static size_t resource_load_byte_range(int id,size_t offset,void*p,size_t length){
 static const char *files[]={"resources/encounters.bin","resources/levelpack.bin","resources/specials.bin","resources/scenery.bin","resources/actors.bin",
  "resources/evolutions.bin","resources/evo-fx.bin","resources/small-actors.bin","resources/small-evolutions.bin","resources/legend-fx.bin"};
 static uint8_t bytes[RESOURCE_COUNT][256*1024];static size_t sizes[RESOURCE_COUNT];
 assert(id>=0&&id<RESOURCE_COUNT);
 if(!sizes[id]){
  FILE *f=fopen(files[id],"rb");assert(f);
  sizes[id]=fread(bytes[id],1,sizeof bytes[id],f);fclose(f);
 }
 assert(offset+length<=sizes[id]);
 if(id==RESOURCE_ID_SPECIALS){
  assert(length==258 && offset%258==0 && offset/258<45);
  special_records|=UINT64_C(1)<<(offset/258);
 }
 reads[id]++;memcpy(p,bytes[id]+offset,length);
 if(id==RESOURCE_ID_SPECIALS || id==RESOURCE_ID_SCENERY)
  assert(2+((uint8_t*)p)[0]*((uint8_t*)p)[1]<=length);
 return length;
}
typedef struct {const uint32_t *durations;int num_segments;} VibePattern;
typedef struct {int note,wave,ms,volume,stop;} SpeakerNote;
enum {SpeakerWaveformSquare,SpeakerWaveformTriangle};
static int sounds,singles,doubles;
static void speaker_play_notes(const SpeakerNote*n,int count,int vol){
 assert(count>0 && vol>=0 && vol<=100);
 for(int i=0;i<count;i++)assert(n[i].ms>0 && n[i].note>=0 && n[i].note<=127);
 sounds++;
}
static void speaker_play_tone(int hz,int ms,int vol,int wave){assert(hz>0 && ms>0 && vol>=0 && vol<=100);sounds++;}
static void vibes_enqueue_custom_pattern(VibePattern p){
 assert(p.num_segments==1 || p.num_segments==3);
 for(int i=0;i<p.num_segments;i++)assert(p.durations[i]>0);
 if(p.num_segments==1)singles++;else doubles++;
}
static AppTimer handle;
static AppTimer *app_timer_register(int ms,void (*cb)(void*),void*ctx){
 assert(ms>0 && cb && !handle.cb);handle=(AppTimer){ms,cb};return &handle;
}
static void app_timer_cancel(AppTimer*t){assert(t==&handle && t->cb);handle.cb=NULL;}
#define click_recognizer_get_button_id(ref) (ref)
#define layer_mark_dirty(l) ((void)0)
static int saved_values[40];
static bool has_value[40];
static void persist_write_int(int k,int value){
 assert(k>=0 && k<40);has_value[k]=true;saved_values[k]=value;
}
#define persist_write_bool(k,x) persist_write_int(k,x)
#define persist_exists(k) has_value[k]
#define persist_read_int(k) saved_values[k]
#define persist_read_bool(k) (saved_values[k]!=0)
#define light_enable(x) ((void)0)
#define speaker_stop() ((void)0)
#define vibes_cancel() ((void)0)
#define vibes_short_pulse() ((void)0)
#define window_stack_pop(x) ((void)0)
#define window_create() NULL
#define window_get_root_layer(x) NULL
#define layer_get_bounds(l) GRect(0,0,200,228)
#define window_set_click_config_provider(a,b) ((void)0)
#define window_single_click_subscribe(...) ((void)0)
#define window_long_click_subscribe(...) ((void)0)
#define layer_set_update_proc(a,b) ((void)0)
#define window_stack_push(a,b) ((void)0)
#define app_event_loop() ((void)0)
#define app_focus_service_subscribe(handler) ((void)(handler))
#define app_focus_service_unsubscribe() ((void)0)
#define window_destroy(x) ((void)0)
