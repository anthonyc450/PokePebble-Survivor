#include <pebble.h>
#include "game.h"
#include "feedback.h"

static Window *win;
static Layer *layer;
static AppTimer *timer;
static int cx,cy;
static void save_lab(void){
 persist_write_int(10,wallet);
}
static void bank_coins(void){
#ifdef PBL_PLATFORM_EMERY
 if(expedition() && g.mode!=WON)g.coins=0;
#endif
 wallet+=g.coins;g.coins=0;save_lab();
}
static bool up,down;
#define HOLD_MS 260
#define SEA PBL_IF_COLOR_ELSE(GColorOxfordBlue,GColorBlack)
#define MINT PBL_IF_COLOR_ELSE(GColorMediumSpringGreen,GColorWhite)
#define GOLD PBL_IF_COLOR_ELSE(GColorChromeYellow,GColorWhite)
#define RED PBL_IF_COLOR_ELSE(GColorSunsetOrange,GColorWhite)
#ifdef PBL_PLATFORM_EMERY
#define SMALL FONT_KEY_GOTHIC_18_BOLD
#define MID FONT_KEY_GOTHIC_24_BOLD
#define BIG FONT_KEY_GOTHIC_28_BOLD
#else
#define SMALL FONT_KEY_GOTHIC_14_BOLD
#define MID FONT_KEY_GOTHIC_18_BOLD
#define BIG FONT_KEY_GOTHIC_24_BOLD
#endif
static bool lit;
static void sync_light(void){
 bool wanted=g.mode==RUN || g.mode==BOOST || g.mode==SPECIAL;
 if(lit!=wanted){light_enable(wanted);lit=wanted;}
}
static const char *names[]={"Charmander","Bulbasaur","Squirtle","Pikachu",
 "Chikorita","Cyndaquil","Totodile","Treecko","Torchic","Mudkip",
 "Turtwig","Chimchar","Piplup","Snivy","Tepig","Oshawott",
 "Chespin","Fennekin","Froakie","Rowlet","Litten","Popplio",
 "Grookey","Scorbunny","Sobble"};
static const char *cards[]={"Ember","Vine Whip","Water Gun","Thunder Shock","Bubble","Discharge","Rock Slide","Vitality","Attack","Haste","Magnet"};
#ifndef PBL_PLATFORM_EMERY
static const char *details[]={"Fire projectile","Sweeping strike","Water projectile","Rapid lightning","Radial burst","Electric aura","Falling rocks","+2 HP, heal 5","+1 all damage","Faster moves","Wider pickup"};
#endif
static const char *credits[]={
 "PokeTide by Mnilax","https://x.com/","Mnilax","https://github.com/","Mnilax/poketide",
 "SpriteCollab","CC BY-NC 4.0","CHUNSOFT","ShyStarryRain","SilverDeoxys563","Emboarger","Tacocoa",
 "Frames adapted","for Pebble","Pokemon artwork","Nintendo / Creatures","GAME FREAK"
};
static int page;
static bool settings;
enum { VOLUME_KEY=2, VIBRATION_KEY=3 };
#ifdef PBL_PLATFORM_EMERY
#include "orientation.h"
enum { LAYOUT_KEY=5, OFF_LAYOUT_KEY=7, CLASSIC_LAYOUT=0, SIDEWAYS=4, LAYOUT_COUNT=5 };
static int layout=CLASSIC_LAYOUT,off_layout=SIDEWAYS,layout_choice;
static bool layout_menu;
static const char *layout_names[]={"Classic","Side taps","Flip holds","Flip side taps","Sideways"};
static int selected_layout(bool side){return side?off_layout:layout;}
static int layout_count(void){return off_wrist || wear_prompt?LAYOUT_COUNT:SIDEWAYS;}
static bool vertical_hold(void){
 int k=selected_layout(off_wrist);
 return k==SIDEWAYS || (k&1);
}
static int control_direction(int dir,bool vertical){
 int k=selected_layout(off_wrist);
 // With the three buttons below the screen, Down is the left button.
 // Both tap and hold must follow its physical position.
 if(k==SIDEWAYS)return view_turn<0?-dir:dir;
 return !vertical && (k&2)?-dir:dir;
}
static void control_step(int dir,bool held){
 int pixels=held?4:10;
 bool vertical=held==vertical_hold();
 int delta=pixels*control_direction(dir,vertical);
 move_hero(vertical?0:delta,vertical?delta:0);
}
static void restore_layouts(void){
 int saved=persist_exists(LAYOUT_KEY)?persist_read_int(LAYOUT_KEY):CLASSIC_LAYOUT;
 layout=saved>=0 && saved<SIDEWAYS?saved:CLASSIC_LAYOUT;
 saved=persist_exists(OFF_LAYOUT_KEY)?persist_read_int(OFF_LAYOUT_KEY):SIDEWAYS;
 off_layout=saved>=0 && saved<LAYOUT_COUNT?saved:SIDEWAYS;
}
#endif

static void change_setting(ButtonId b){
 stop_feedback();
#ifdef PBL_PLATFORM_EMERY
 if(layout_menu){
  int count=layout_count();
  if(b==BUTTON_ID_BACK)layout_menu=false;
  else if(b==BUTTON_ID_SELECT){
   if(off_wrist || wear_prompt){
    off_layout=layout_choice;persist_write_int(OFF_LAYOUT_KEY,off_layout);
   }else{
    layout=layout_choice;persist_write_int(LAYOUT_KEY,layout);
   }
   layout_menu=false;
  }else layout_choice=(layout_choice+count+(b==BUTTON_ID_UP?-1:1))%count;
  return;
 }
#endif
 if(b==BUTTON_ID_BACK){
  settings=false;
 }else if(b==BUTTON_ID_SELECT){
  vibration=!vibration;
  persist_write_bool(VIBRATION_KEY,vibration);
  if(vibration)vibes_short_pulse();
 }else{
  volume+=b==BUTTON_ID_UP?10:-10;
  if(volume<0)volume=0;
  if(volume>100)volume=100;
  persist_write_int(VOLUME_KEY,volume);
#ifdef PBL_PLATFORM_EMERY
  if(volume)speaker_play_tone(784,75,volume,SpeakerWaveformTriangle);
#endif
 }
}
#ifdef PBL_PLATFORM_EMERY
#include "effects_art.h"
static int level_frame;
#endif
static void label(GContext *c,const char *s,int y,const char *font,GColor ink){
 if(g.mode!=RUN)y=y*cy/84;
 graphics_context_set_text_color(c,ink);
 graphics_draw_text(c,s,fonts_get_system_font(font),GRect(0,cy+y,2*cx,32),
 GTextOverflowModeTrailingEllipsis,GTextAlignmentCenter,NULL);
}
static void box(GContext *c,int x,int y,int w,int h,GColor col){
 if(g.mode!=RUN && w!=2*cx){
  int right=(x+w)*cx/72,bottom=(y+h)*cy/84;
  x=x*cx/72;y=y*cy/84;
  w=right-x;h=bottom-y;
 }
 graphics_context_set_fill_color(c,col);
 graphics_fill_rect(c,GRect(cx+x,cy+y,w,h),0,GCornerNone);
}
#ifdef PBL_PLATFORM_EMERY
static void paint(GContext *c,const unsigned char *frame,int x,int y,int scale){
 int width=*frame++,height=*frame++;
 for(int j=0;j<height;j++){
  for(int i=0;i<width;i++){
   unsigned char pixel=*frame++;
   if(!pixel)continue;
#ifdef PBL_COLOR
   GColor color=(GColor){.argb=pixel};
#else
   GColor color=pixel==192?GColorBlack:GColorWhite;
#endif
   box(c,x-width*scale/2+i*scale,y-height*scale/2+j*scale,scale,scale,color);
  }
 }
}
#endif
#include "direction.h"
#include "effects.h"
#include "terrain.h"
static void terrain_tile(GContext *c,const unsigned char *tile,int x,int y,int flip){
 int w=*tile++,h=*tile++;
#ifdef PBL_COLOR
 const uint8_t palette[]={0,0xc0,0xc5,0xc8,0xd9,0xd4,0xd5,0xea,0xff,0xc6,0xdb};
#endif
 for(int j=0;j<h;j++){
  for(int i=0;i<w;){
   int k=i+1,code=tile[i];
   while(k<w && tile[k]==code)k++;
#ifdef PBL_COLOR
   if(code){
    GColor col=(GColor){.argb=palette[code]};
    box(c,x+(flip?w-k:i),y+j,k-i,1,col);
   }
#else
   if(code==1 || code==8)box(c,x+(flip?w-k:i),y+j,k-i,1,GColorWhite);
#endif
   i=k;
  }
  tile+=w;
 }
}
static void meadow(GContext *c){
#ifdef PBL_COLOR
 box(c,-cx,-FIELD,2*cx,2*FIELD+1,GColorDarkGreen);
 // Fixed ground texture keeps the combat random sequence independent of rendering.
 for(int i=0;i<FIELD*2;i++){
  int x=(i*53)%(2*cx-3)-cx+1,y=(i*i*7+i*13)%(2*FIELD-3)-FIELD+1;
  box(c,x,y,2,1,GColorIslamicGreen);
 }
#endif
 for(int side=-1;side<=1;side+=2){
#ifdef PBL_PLATFORM_EMERY
  terrain_tile(c,tuft,side*62-7,side*60,side>0);
  terrain_tile(c,tuft,side*78-7,-side*39,side<0);
  terrain_tile(c,tuft,side*21-7,-side*76,side<0);
#endif
  terrain_tile(c,tuft,side*46-7,side*45,side>0);
  terrain_tile(c,tuft,side*35-7,side*48,side>0);
  terrain_tile(c,tuft,side*56-7,-side*26,side<0);
 }
 for(int i=0;i<6;i++){
  const Block *b=&terrain[i];
  terrain_tile(c,i<4?oak:stone,b->x-b->w,b->y-b->h,b->x>0);
 }
 int edge=terrain[6].x+terrain[6].w;
 box(c,-cx,-15,cx+edge,31,PBL_IF_COLOR_ELSE(GColorCobaltBlue,GColorBlack));
#ifdef PBL_COLOR
 terrain_tile(c,bank,edge-10,-15,0);
#else
 box(c,edge,-15,1,31,GColorWhite);
 for(int i=-15;i<=15;i+=30)box(c,-cx,i,cx+edge,1,GColorWhite);
#endif
 for(int i=0;i<3;i++)box(c,edge-19+(g.ticks/5+i*3)%5,-9+i*9,5,1,PBL_IF_COLOR_ELSE(GColorVividCerulean,GColorWhite));
#ifdef PBL_COLOR
 for(int i=0;i<5;i++){
  int x=27+i*7,y=-51+(i*3)%8;
  box(c,x,y,2,2,i%2?GColorMelon:GColorRajah);
  box(c,x-1,y+2,2,1,GColorIslamicGreen);
 }
#endif
}
#ifdef PBL_PLATFORM_EMERY
#include "world_view.h"
#endif
#include "evolution_view.h"
// Reserve the full height of either actor even while its animation narrows.
// If they occupy opposite edges, the band between them is always clear.
#ifdef PBL_PLATFORM_EMERY
enum { NOTICE_H=22, NOTICE_TOP=-FIELD+5 };
#else
enum { NOTICE_H=20, NOTICE_TOP=-FIELD+1 };
#endif
static bool notice_clear(int y){
 // Partner frames are at most 21 pixels. Allow one clear row.
 if(g.y>=y-11 && g.y<y+NOTICE_H+11)return false;
 if(!g.m[0].hp)return true;
#ifdef PBL_PLATFORM_EMERY
 if(!on_screen(g.m[0].x,g.m[0].y))return true;
#endif
 int boss=boss_view_y(),margin=BOSS_PIXELS/2+1;
 return boss<y-margin || boss>=y+NOTICE_H+margin;
}
static int notice_y(void){
 if(notice_clear(NOTICE_TOP))return NOTICE_TOP;
 if(notice_clear(FIELD-NOTICE_H))return FIELD-NOTICE_H;
 return -NOTICE_H/2;
}
static void draw_notice(GContext *c,const char *text,int half_width,GColor ink){
 int y=notice_y();
 box(c,-half_width,y,2*half_width,NOTICE_H,SEA);
 graphics_context_set_text_color(c,ink);
 graphics_draw_text(c,text,fonts_get_system_font(SMALL),GRect(0,cy+y,2*cx,NOTICE_H),
                    GTextOverflowModeTrailingEllipsis,GTextAlignmentCenter,NULL);
}
static void draw_scene(Layer *l,GContext *c){
 char buf[40];
 box(c,-cx,-cy,2*cx,2*cy,SEA);
 if(g.mode==BOOST && evolution_frame){evolution_view(c);return;}
#ifdef PBL_PLATFORM_EMERY
  if(layout_menu){
   int k=layout_choice;
   bool side=off_wrist || wear_prompt;
   snprintf(buf,sizeof buf,"%s   %d/%d",side?"OFF WRIST":"CONTROLS",k+1,layout_count());
   label(c,buf,-82,SMALL,MINT);
   label(c,layout_names[k],-66,BIG,GColorWhite);
   label(c,k==SIDEWAYS?"Follows either rotation":k==selected_layout(side)?"Current layout":!side && k==CLASSIC_LAYOUT?"Default layout":"Preview",-42,FONT_KEY_GOTHIC_14_BOLD,GOLD);
   const char *buttons[]={"Tap Up","Tap Down","Hold Up","Hold Down"};
   const char *outer[]={"Tap Left","Tap Right","Hold Left","Hold Right"};
   for(int i=0;i<4;i++){
    bool horiz=((i<2)==(k==SIDEWAYS || (k&1)!=0));
    const char *dir=horiz?(((i&1)!=0)^((k&2)!=0)?"Right":"Left"):(i&1?"Down":"Up");
    int y=cy+(-29+i*16)*cy/84;
    graphics_context_set_text_color(c,GColorWhite);
    graphics_draw_text(c,k==SIDEWAYS?outer[i]:buttons[i],fonts_get_system_font(SMALL),GRect(24,y,90,22),
      GTextOverflowModeTrailingEllipsis,GTextAlignmentLeft,NULL);
    graphics_context_set_text_color(c,MINT);
    graphics_draw_text(c,dir,fonts_get_system_font(SMALL),GRect(117,y,66,22),
      GTextOverflowModeTrailingEllipsis,GTextAlignmentCenter,NULL);
   }
   label(c,"UP / DOWN  Browse",41,SMALL,GOLD);
   label(c,"SELECT Save    BACK Cancel",63,FONT_KEY_GOTHIC_14_BOLD,GColorWhite);
   return;
  }
#endif
 if(settings){
#ifdef PBL_PLATFORM_EMERY
  label(c,"Settings",-83,MID,MINT);
  snprintf(buf,sizeof buf,"Volume  %d%%",volume);
  label(c,buf,-63,SMALL,GColorWhite);
  label(c,"UP / DOWN  Adjust",-49,FONT_KEY_GOTHIC_14_BOLD,GOLD);
  label(c,vibration?"Vibration  On":"Vibration  Off",-32,SMALL,GColorWhite);
  label(c,"SELECT  Toggle",-18,FONT_KEY_GOTHIC_14_BOLD,GOLD);
  snprintf(buf,sizeof buf,"Controls  %s",layout_names[selected_layout(off_wrist)]);
  label(c,buf,-1,SMALL,MINT);
  label(c,"Hold UP or DOWN to edit",13,FONT_KEY_GOTHIC_14_BOLD,GOLD);
  label(c,turn_lock==AUTO_TURN?"Off wrist   Auto":side_name(turn_lock),30,SMALL,GColorWhite);
  label(c,turn_lock==AUTO_TURN?"Hold SELECT to lock":"Hold SELECT to unlock",44,FONT_KEY_GOTHIC_14_BOLD,GOLD);
  label(c,"BACK  Done",62,SMALL,MINT);
#else
  label(c,"Settings",-78,BIG,MINT);
  if(volume)snprintf(buf,sizeof buf,"Volume  %d%%",volume);
  else snprintf(buf,sizeof buf,"Volume  Off");
  label(c,buf,-46,MID,GColorWhite);
  for(int i=0;i<10;i++)
   box(c,-54+i*11,-20,8,i*10<volume?8:2,i*10<volume?GOLD:GColorWhite);
  label(c,"UP / DOWN  Volume",-10,SMALL,MINT);
  label(c,vibration?"Vibration  On":"Vibration  Off",13,MID,GColorWhite);
  label(c,"SELECT  Toggle",36,SMALL,GOLD);
  label(c,"BACK  Done",59,SMALL,MINT);
#endif
  return;
 }
#ifdef PBL_PLATFORM_EMERY
 if(g.mode==SETUP){setup_view(c);return;}
 if(g.mode==SPECIAL){special_menu(c);return;}
#endif
 if(g.mode!=RUN){
  for(int i=0;i<12;i++){
   int x=44+(i*13)%24,y=i*9-50;
   box(c,x,y,2,2,MINT);box(c,-x,-y,2,2,MINT);
  }
  if(g.mode==LAB){
   label(c,"Partner Lab",-76,BIG,GOLD);
   portrait(c,roster_actor(g.choice),0,-29,2);
   snprintf(buf,sizeof buf,"%s +%d HP",names[g.choice],training[g.choice]);
   label(c,buf,-6,MID,GColorWhite);
   snprintf(buf,sizeof buf,"%d coins",wallet);
   label(c,buf,16,SMALL,GOLD);
   if(training[g.choice]>=5)snprintf(buf,sizeof buf,"Max training");
   else snprintf(buf,sizeof buf,"+1 HP for %d",price(g.choice));
   label(c,buf,35,MID,MINT);
   label(c,"SELECT Buy   BACK",60,SMALL,GColorWhite);
  }else if(g.mode==MOVES){
   label(c,form_name(partner_actor()),-83,BIG,MINT);
   for(int i=0;i<SLOTS;i++){
    if(i<g.used)snprintf(buf,sizeof buf,"%s  %d",cards[g.slots[i]],g.rank[g.slots[i]]);
    else snprintf(buf,sizeof buf,"- Empty -");
#ifdef PBL_PLATFORM_EMERY
    int y=-58+29*i;
    label(c,buf,y,SMALL,i<g.used?GColorWhite:GOLD);
    if(i<g.used){
     int id=g.slots[i],delay=cooldown(id);
     int beats=strong_against(move_element(id));
     snprintf(buf,sizeof buf,"%d dmg  %d.%ds%s%s",boon_damage(id,g.rank[id]),delay/10,delay%10,
      beats>0?"  vs ":"",beats>0?types[beats]:"");
     label(c,buf,y+14,SMALL,MINT);
    }
#else
    label(c,buf,-42+22*i,MID,i<g.used?GColorWhite:GOLD);
#endif
   }
#ifdef PBL_PLATFORM_EMERY
   label(c,has_special(g.special.selected)?"Hold SELECT for special":"Pick a special boon",49,SMALL,GOLD);
#endif
   label(c,"SELECT  Resume",63,SMALL,MINT);
  }else if(g.mode==PICK && g.choice==LAB_ITEM){
   label(c,"Partner Lab",-62,BIG,GOLD);
   snprintf(buf,sizeof buf,"%d coins",wallet);
   label(c,buf,-13,MID,GColorWhite);
   label(c,"SELECT  Open",36,SMALL,MINT);
  }else if(g.mode==PICK && g.choice==SETTINGS_ITEM){
   label(c,"Settings",-67,BIG,MINT);
   label(c,"Sound & vibration",-16,MID,GColorWhite);
   label(c,"SELECT  Open",34,SMALL,GOLD);
   label(c,"UP / DOWN  Pick",55,SMALL,GColorWhite);
  }else if(g.mode==PICK && g.choice==CREDITS_ITEM){
   label(c,"Credits",-76,BIG,GOLD);
   for(int i=0;i<6;i++)if(page*6+i<17)label(c,credits[page*6+i],-44+i*16,SMALL,GColorWhite);
   label(c,"SELECT  More",57,SMALL,MINT);
  }else if(g.mode==PICK){
   label(c,"PokePebble",-82,BIG,GOLD);
   snprintf(buf,sizeof buf,"SURVIVOR   %d/%d",g.choice+1,PARTNERS);
   label(c,buf,-61,SMALL,MINT);
   portrait(c,roster_actor(g.choice),0,-21,2);
   label(c,names[g.choice],1,MID,GColorWhite);
   label(c,cards[partner_move(g.choice)],21,MID,MINT);
   label(c,"SELECT  Play",43,SMALL,GOLD);
   label(c,"UP/DOWN   Hold D +3",61,SMALL,GColorWhite);
  }else if(g.mode==BOOST){
   snprintf(buf,sizeof buf,"Level %d",g.level);
#ifdef PBL_PLATFORM_EMERY
   if(boon_open){boon_view(c);return;}
   label(c,buf,-81,BIG,MINT);
   portrait(c,partner_actor(),0,-39,1);
   if(level_frame<12){
    draw_packed(c,load_record(RESOURCE_ID_LEVELS,level_frame),0,-45,1,false);
   }
#else
   label(c,buf,-73,BIG,MINT);
#endif
   for(int i=0;i<g.offer_count;i++){
    int y=-33+27*i;
#ifdef PBL_PLATFORM_EMERY
    y=-21+25*i;
#endif
    if(g.choice==i)box(c,-59,y,118,25,GOLD);
    int id=g.offers[i];
#ifdef PBL_PLATFORM_EMERY
    if(id>=BOON_BASE){
     int move=id-BOON_BASE;
     box(c,-57,y+3,21,19,SEA);
     move_icon(c,move,-47,y+12);
     label(c,special_names[move],y+2,SMALL,g.choice==i?GColorBlack:MINT);
     continue;
    }
#endif
    if(!g.rank[id])snprintf(buf,sizeof buf,"+ %s",cards[id]);
    else snprintf(buf,sizeof buf,"%s %d",cards[id],g.rank[id]+1);
    label(c,buf,y,MID,g.choice==i?GColorBlack:GColorWhite);
   }
#ifdef PBL_PLATFORM_EMERY
   label(c,"SELECT  Details",58,SMALL,MINT);
#else
   label(c,details[g.offers[g.choice]],58,SMALL,MINT);
#endif
  }else if(g.mode==PAUSE){
   label(c,"Paused",-71,BIG,MINT);
#ifdef PBL_PLATFORM_EMERY
   snprintf(buf,sizeof buf,"%s",modes[world.mode]);
#else
   snprintf(buf,sizeof buf,"Wave %d / %d",g.wave,WAVES);
#endif
   label(c,buf,-35,MID,GColorWhite);
#ifdef PBL_PLATFORM_EMERY
   label(c,scenes[world.map].name,-11,SMALL,GColorWhite);
#else
   label(c,"Dodge red rings",-15,SMALL,GColorWhite);
#endif
   label(c,"UP  Settings",9,MID,GOLD);
   label(c,"SELECT  Resume",39,SMALL,MINT);
   label(c,"BACK  Quit",56,SMALL,GColorWhite);
  }else{
   label(c,g.mode==WON?"Victory!":"Run over",-73,BIG,GOLD);
   portrait(c,partner_actor(),0,-23,1);
   snprintf(buf,sizeof buf,"%d kills   %ds",g.kills,g.ticks/10);
   label(c,buf,-6,MID,GColorWhite);
   snprintf(buf,sizeof buf,"Lab  %d coins",wallet);
   label(c,buf,17,MID,MINT);
   label(c,"SELECT  Retry",51,SMALL,GOLD);
  }
  return;
 }
#ifdef PBL_PLATFORM_EMERY
 landscape(c);
 if(world.cast.count && (g.warning || world.cast.flash))legend_warning(c);
#else
 meadow(c);
#endif
 for(int i=0;i<32;i++)if(g.gems[i].hp){
  int x=g.gems[i].x,y=g.gems[i].y;
#ifdef PBL_PLATFORM_EMERY
  if(!on_screen(x,y))continue;
#endif
  box(c,x-2,y-2,5,5,SEA);
  box(c,x-2,y,5,1,MINT);box(c,x,y-2,1,5,MINT);
 }
 for(int i=0;i<COUNT;i++)if(g.m[i].hp)
#ifdef PBL_PLATFORM_EMERY
  enemy_sprite(c,i);
#else
  draw_enemy_actor(c,i,g.kind[i]);
#endif
 GPoint p=GPoint(cx+g.x,cy+g.y);
 draw_effects(c);
 if(g.guard){
  graphics_context_set_stroke_color(c,g.flash?RED:GOLD);
  graphics_draw_circle(c,p,14);
 }
 if(g.warning){
#ifdef PBL_PLATFORM_EMERY
  if(!world.cast.count)boss_warning(c);
#else
  GPoint mark=GPoint(cx+g.hazard_x,cy+g.hazard_y);
  graphics_context_set_stroke_color(c,g.warning%2?RED:GColorWhite);
  graphics_draw_circle(c,mark,16);
  graphics_draw_circle(c,mark,g.warning);
#endif
 }
#ifdef PBL_PLATFORM_EMERY
 bool phasing=g.special.selected==PHANTOM_FORCE && g.special.ttl>6;
 incoming_shot(c);
 if(!phasing)draw_partner(c);
 bool marked=g.warning && world.cast.count;
 if(g.special.locked_hint){
  draw_notice(c,"Pick a special boon",84,GOLD);
 }else if(g.special.miss || (g.special.ttl && special_life[g.special.selected]-g.special.ttl<7)){
  const char *text=g.special.miss?"No target in range":special_names[g.special.selected];
  draw_notice(c,text,76,MINT);
 }else if(!marked && world.slide){
  snprintf(buf,sizeof buf,"Panel %d, %d",world.col,world.row);
  draw_notice(c,buf,60,GOLD);
 }else if(!marked && (g.ticks<30 || g.ticks%200<20 || (world.mode==CAVE && world.wait))){
  const char *hint=scenes[world.map].name;
  if(world.mode==CAVE)hint=world.wait?"Floor cleared":"Candles heal";
  if(expedition())hint=pad_window()?"Hold green pad":"Loot gold crates";
  if(world.portal)hint="Blue rift open";
  if(world.rift)hint=types[world.map-TYPE_BASE];
  if(g.ticks>=15 && g.ticks<30)hint=has_special(g.special.selected)?"Hold SELECT for special":"Boons unlock specials";
  draw_notice(c,hint,83,GOLD);
 }
#else
 draw_partner(c);
 if(g.ticks<35 || g.ticks%WAVE_TICKS<22){
  if(g.finale)snprintf(buf,sizeof buf,"Final boss");
  else if(g.wave==4)snprintf(buf,sizeof buf,"Dodge rings!");
  else if(g.ticks<35)snprintf(buf,sizeof buf,"SELECT  Moves");
  else snprintf(buf,sizeof buf,"Wave %d",g.wave);
  draw_notice(c,buf,51,GOLD);
 }
#endif
 box(c,-cx,-cy,2*cx,cy-FIELD,SEA);
 box(c,-cx,FIELD+1,2*cx,cy-FIELD,SEA);
 int width=FIELD==89?190:96;
 if(g.m[0].hp)box(c,-width/2,-FIELD-3,width*g.m[0].hp/g.boss_hp+1,3,RED);
#ifdef PBL_PLATFORM_EMERY
 if(!view_turn){
#endif
 int filled=width*g.xp/xp_needed();
 box(c,-width/2,FIELD+1,width,3,PBL_IF_COLOR_ELSE(GColorDarkGray,GColorBlack));
 if(filled>0)box(c,-width/2,FIELD+1,filled>width?width:filled,3,MINT);
#ifdef PBL_PLATFORM_EMERY
 }
#endif
 snprintf(buf,sizeof buf,"HP %d/%d   %d:%02d   W%d",g.hp,g.maxhp,g.ticks/600,g.ticks/10%60,g.wave);
#ifdef PBL_PLATFORM_EMERY
 int sec=world.rift?world.rift/10:world.mode==ENDLESS?(600-world.phase)/10:world.elapsed/10;
 snprintf(buf,sizeof buf,"HP%d/%d  %d:%02d  %s%d +%d",g.hp,g.maxhp,sec/60,sec%60,world.mode==CAVE?"F":"W",world.mode==CAVE?cave_floor():g.wave,world.hard);
#endif
#ifdef PBL_PLATFORM_EMERY
 if(view_turn)label(c,buf,-cy-4,FONT_KEY_GOTHIC_14_BOLD,GColorWhite);
 else if(strlen(buf)>23)label(c,buf,-cy+2,FONT_KEY_GOTHIC_14_BOLD,GColorWhite);
 else
#endif
 label(c,buf,-cy,SMALL,GColorWhite);
#ifdef PBL_PLATFORM_EMERY
 snprintf(buf,sizeof buf,"Lv%d  XP%d/%d  $%d",g.level,g.xp,xp_needed(),g.coins);
 if(g.level_wait && g.xp>=xp_needed())
  snprintf(buf,sizeof buf,"Lv%d  Next %ds  $%d",g.level,(g.level_wait+9)/10,g.coins);
 if(expedition())snprintf(buf,sizeof buf,"Lv%d Bag %d/12 %s",g.level,world.remaining,pad_window()?"Board!":"Loot");
 if(g.warning){
  static const char *dodge[]={"Dodge","Hold UP/DN","Tap UP/DN","Dodge"};
  int hint=hazard();
  if(vertical_hold() && (hint==1 || hint==2))hint=3-hint;
  const char *action=dodge[hint];
  if(selected_layout(off_wrist)==SIDEWAYS && (hint==1 || hint==2))
   action=hint==1?"Hold L/R":"Tap L/R";
  if(world.cast.count)action=signatures[world.cast.id].move;
  snprintf(buf,sizeof buf,"%s%s  %d.%ds",action,world.cast.count && world.cast.second?"+":"",g.warning/10,g.warning%10);
 }
 if(view_turn){
  char status[56],charge[12];
  if(!has_special(g.special.selected))snprintf(charge,sizeof charge,"Locked");
  else if(g.special.cool)snprintf(charge,sizeof charge,"%ds",(g.special.cool+9)/10);
  else snprintf(charge,sizeof charge,"Ready");
  snprintf(status,sizeof status,"%s   %s",buf,charge);
  label(c,status,FIELD-3,FONT_KEY_GOTHIC_14_BOLD,GOLD);
 }else special_hud(c,buf);
#else
 snprintf(buf,sizeof buf,"Lv%d   XP %d/%d   $%d",g.level,g.xp,xp_needed(),g.coins);
 label(c,buf,FIELD+3,SMALL,GOLD);
#endif
}
#ifdef PBL_PLATFORM_EMERY
// Drawing can be suspended independently of app timers. Keep at most one
// combat update outstanding and never replay missed time after an overlay.
static bool obscured,frame_pending;
static void focus_changed(bool focused){
 obscured=!focused;
 up=down=false;
 if(!focused)stop_feedback();
 else if(layer)layer_mark_dirty(layer);
}
static bool wait_for_frame(void){
 if(obscured)return true;
 if(frame_pending)layer_mark_dirty(layer);
 return frame_pending;
}
#endif
static void draw(Layer *l,GContext *c){
#ifdef PBL_PLATFORM_EMERY
 frame_pending=false;
 if(view_turn){
  int native_cy=cy;
  cy=100;draw_scene(l,c);cy=native_cy;
  rotate_scene(c);return;
 }
#endif
 draw_scene(l,c);
}
#ifdef PBL_PLATFORM_EMERY
static void animate_level(void *ctx){
 timer=NULL;
 if(g.mode!=BOOST)return;
 level_frame++;
 layer_mark_dirty(layer);
 if(level_frame<12)timer=app_timer_register(90,animate_level,NULL);
}
#endif
static void step(void *ctx){
 timer=NULL;
 int hp_before=g.hp;
#ifdef PBL_PLATFORM_EMERY
 if(wait_for_frame()){
  timer=app_timer_register(100,step,NULL);
  return;
 }
 frame_pending=true;
 int dir=down-up;
 if(vertical_hold()){
  if(dir)move_hero(0,control_direction(dir,true)*(4+(world.mode==MEGA && (g.ticks+1)%3==0)));
  tick(0);
 }else tick(control_direction(dir,false));
#else
 tick(down-up);
#endif
 hit_feedback(g.hp<hp_before,g.landed);
 if(g.mode==BOOST){
  if(growth(g.level)>growth(g.level-1)){
   evolution_frame=1;
   timer=app_timer_register(100,animate_evolution,NULL);
  }
#ifdef PBL_PLATFORM_EMERY
  boon_open=false;
  level_frame=evolution_frame?12:0;
  if(!evolution_frame)timer=app_timer_register(90,animate_level,NULL);
#endif
 }
 if(g.mode!=RUN)up=down=false;
 if(g.mode==LOST||g.mode==WON){
  bank_coins();
 }
 sync_light();
 layer_mark_dirty(layer);
 if(g.mode==RUN)timer=app_timer_register(100,step,NULL);
}
static void press(ClickRecognizerRef ref,void *ctx){
 ButtonId b=click_recognizer_get_button_id(ref);
 if(g.mode==BOOST && evolution_frame){
  if(b==BUTTON_ID_SELECT && evolution_frame>SWAP_FRAME){
   if(timer)app_timer_cancel(timer);
   timer=NULL;evolution_frame=0;
   layer_mark_dirty(layer);
  }
  return;
 }
#ifdef PBL_PLATFORM_EMERY
 if(layout_menu){change_setting(b);layer_mark_dirty(layer);return;}
 if(g.mode==BOOST){
  if(b==BUTTON_ID_BACK){
   boon_open=false;
  }else if(b==BUTTON_ID_SELECT){
   if(timer)app_timer_cancel(timer);
   timer=NULL;level_frame=12;
   if(!boon_open)boon_open=true;
   else{
    boon_open=false;choose(g.choice);
    if(g.mode==RUN)timer=app_timer_register(100,step,NULL);
   }
  }else g.choice=(g.choice+g.offer_count+(b==BUTTON_ID_UP?-1:1))%g.offer_count;
  sync_light();layer_mark_dirty(layer);return;
 }
 if(g.mode==SPECIAL){
  if(b==BUTTON_ID_UP || b==BUTTON_ID_DOWN){
   special_cursor=next_special(special_cursor,b==BUTTON_ID_UP?-1:1);
  }else{
   g.mode=RUN;
   if(b==BUTTON_ID_SELECT){
    g.landed=false;
    if(fire_special(special_cursor))special_feedback(special_cursor,g.landed);
    if(g.mode==WON)bank_coins();
   }
   if(g.mode==RUN)timer=app_timer_register(100,step,NULL);
  }
  sync_light();layer_mark_dirty(layer);return;
 }
 if(g.mode==SETUP){
  if(wear_prompt){
   if(b==BUTTON_ID_BACK)wear_prompt=false;
   else if(b==BUTTON_ID_SELECT){
    wear_prompt=false;apply_wear(wear_choice,wear_choice?wear_lock:turn_lock);advance_row();
   }else wear_choice=!wear_choice;
  }else if(b==BUTTON_ID_BACK){
   if(!row)g.mode=PICK;else row=0;
  }else if(b==BUTTON_ID_SELECT){
   if(!row){wear_choice=off_wrist;wear_lock=turn_lock;wear_prompt=true;}
   else if(row<4)advance_row();
   else{
    begin_run(g.choice,plan,utc_day);
    timer=app_timer_register(100,step,NULL);
   }
  }else change_plan(b==BUTTON_ID_UP?-1:1);
  sync_light();layer_mark_dirty(layer);return;
 }
#endif
 if(settings){
  change_setting(b);
 }else if(g.mode==PAUSE && b==BUTTON_ID_UP){
  settings=true;
 }else if(b==BUTTON_ID_BACK){
  if(g.mode==RUN){
   g.mode=PAUSE;up=down=false;
   stop_feedback();
   if(timer)app_timer_cancel(timer);
   timer=NULL;
  }else if(g.mode==PAUSE){bank_coins();g.mode=PICK;g.choice=g.partner;}
  else if(g.mode==MOVES){g.mode=RUN;timer=app_timer_register(100,step,NULL);}
  else if(g.mode==LAB){g.mode=PICK;g.choice=LAB_ITEM;}
  else if(g.mode!=BOOST)window_stack_pop(true);
 }else if(b==BUTTON_ID_SELECT){
  if(g.mode==RUN){
   g.mode=MOVES;up=down=false;
   if(timer)app_timer_cancel(timer);
   timer=NULL;stop_feedback();
  }
  else{
   if(g.mode==LAB){
    if(train(g.choice)){persist_write_int(11+g.choice,training[g.choice]);save_lab();}
   }
   else if(g.mode==PICK && g.choice==LAB_ITEM){g.mode=LAB;g.choice=g.partner;}
   else if(g.mode==PICK && g.choice==SETTINGS_ITEM)settings=true;
   else if(g.mode==PICK && g.choice==CREDITS_ITEM)page=(page+1)%3;
#ifdef PBL_PLATFORM_EMERY
   else if(g.mode==PICK){utc_day=(int)(time(NULL)/86400);row=0;alternate_mega=false;g.mode=SETUP;}
#else
   else if(g.mode==PICK)start(g.choice);
#endif
   else if(g.mode==BOOST){if(timer)app_timer_cancel(timer);timer=NULL;choose(g.choice);}
   else if(g.mode==PAUSE||g.mode==MOVES)g.mode=RUN;
   else{g.mode=PICK;g.choice=g.partner;}
   if(g.mode==RUN)timer=app_timer_register(100,step,NULL);
  }
 }else if(g.mode==RUN){
#ifdef PBL_PLATFORM_EMERY
  control_step(b==BUTTON_ID_UP?-1:1,false);
#else
  move_hero(0,b==BUTTON_ID_UP?-10:10);
#endif
 }else if(g.mode==PICK||g.mode==BOOST||g.mode==LAB){
  int items=g.mode==PICK?PICK_ITEMS:g.mode==LAB?PARTNERS:g.offer_count;
  page=0;
  g.choice=(g.choice+items+(b==BUTTON_ID_UP?-1:1))%items;
 }
 sync_light();
 layer_mark_dirty(layer);
}
// Pebble suppresses the single-click callback once a long click fires.
static void hold(ClickRecognizerRef ref,void *ctx){
#ifdef PBL_PLATFORM_EMERY
 if(!layout_menu && (settings || (wear_prompt && wear_choice))){
  layout_menu=true;
  layout_choice=selected_layout(off_wrist || wear_prompt);
  layer_mark_dirty(layer);return;
 }
#endif
 if(!settings && g.mode==PICK && click_recognizer_get_button_id(ref)==BUTTON_ID_UP){
  settings=true;
  layer_mark_dirty(layer);
  return;
 }
 if(!settings && (g.mode==PICK || g.mode==LAB) && click_recognizer_get_button_id(ref)==BUTTON_ID_DOWN){
  g.choice=(g.choice+3)%PARTNERS;
  page=0;layer_mark_dirty(layer);return;
 }
 if(g.mode!=RUN){press(ref,ctx);return;}
 if(click_recognizer_get_button_id(ref)==BUTTON_ID_UP)up=true;else down=true;
#ifdef PBL_PLATFORM_EMERY
 control_step(down-up,true);
#else
 move_hero(4*(down-up),0);
#endif
 sync_light();
 layer_mark_dirty(layer);
}
static void release(ClickRecognizerRef ref,void *ctx){
 if(click_recognizer_get_button_id(ref)==BUTTON_ID_UP)up=false;else down=false;
}
#ifdef PBL_PLATFORM_EMERY
static void select_hold(ClickRecognizerRef ref,void *ctx){
 if(layout_menu)return;
 if(g.mode==SETUP && wear_prompt && wear_choice){
  wear_lock=wear_lock==AUTO_TURN?1:wear_lock==1?-1:AUTO_TURN;
  layer_mark_dirty(layer);return;
 }
 if(settings){
  if(!layout_menu)toggle_rotation();
  return;
 }
 if(g.mode!=RUN){
  // A level-up or result can interrupt the half-second hold in combat.
  // Leave that decision to a fresh tap on the new screen.
  if(g.mode!=SPECIAL && g.mode!=BOOST && g.mode!=WON && g.mode!=LOST)press(ref,ctx);
  return;
 }
 if(!has_special(g.special.selected)){
  g.special.locked_hint=16;
  layer_mark_dirty(layer);
  return;
 }
 if(timer)app_timer_cancel(timer);
 timer=NULL;up=down=false;
 stop_feedback();
 special_cursor=g.special.selected;
 g.mode=SPECIAL;
 layer_mark_dirty(layer);
}
#endif
static void clicks(void *ctx){
 window_single_click_subscribe(BUTTON_ID_SELECT,press);
#ifdef PBL_PLATFORM_EMERY
 window_long_click_subscribe(BUTTON_ID_SELECT,500,select_hold,NULL);
#endif
 window_single_click_subscribe(BUTTON_ID_BACK,press);
 window_single_click_subscribe(BUTTON_ID_UP,press);
 window_single_click_subscribe(BUTTON_ID_DOWN,press);
 window_long_click_subscribe(BUTTON_ID_UP,HOLD_MS,hold,release);
 window_long_click_subscribe(BUTTON_ID_DOWN,HOLD_MS,hold,release);
}
int main(void){
 srand(time(NULL));wallet=persist_read_int(10);
 for(int i=0;i<PARTNERS;i++)training[i]=persist_read_int(11+i);
 if(persist_exists(VOLUME_KEY))volume=persist_read_int(VOLUME_KEY);
 if(persist_exists(VIBRATION_KEY))vibration=persist_read_bool(VIBRATION_KEY);
#ifdef PBL_PLATFORM_EMERY
 restore_layouts();
#endif
 win=window_create();
 window_set_click_config_provider(win,clicks);
 layer=window_get_root_layer(win);
 GRect bounds=layer_get_bounds(layer);
 cx=bounds.size.w/2;cy=bounds.size.h/2;
 layer_set_update_proc(layer,draw);
#ifdef PBL_PLATFORM_EMERY
 app_focus_service_subscribe(focus_changed);
 restore_wear();
#endif
 window_stack_push(win,true);
 app_event_loop();
#ifdef PBL_PLATFORM_EMERY
 app_focus_service_unsubscribe();
 remember_wear();
 set_wear(false);
#endif
 if(g.coins)bank_coins();
 stop_feedback();
 if(timer)app_timer_cancel(timer);
 if(lit)light_enable(false);
 window_destroy(win);
}
