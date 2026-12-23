#pragma once
static const char *modes[]={"Quick Play","Classic","Endless","Daily Challenge","Mega Mode","Gengar's Cave","Amber Ebb","Shore Expedition","Legendary Rift","Judgment","Fusion","Training","Random"};
static const char *tips[]={"6 short waves","30 min to finale","Clear 60s waves","UTC seed, no Lab","Mega vs 2-3x foes","Find healing candles","Loot & evacuate","Hold the landing pad","120s boss fight","Survive Arceus","Two starting moves","Practice, no coins","Random pair & map"};
static const char *types[]={"Normal","Fire","Water","Grass","Electric","Ice","Fighting","Poison","Ground","Flying","Psychic","Bug","Rock","Ghost","Dragon","Dark","Steel","Fairy"};
static const char *mega_names[]={"Charizard X","Mega Alakazam","Primal Kyogre","Mega Manectric"};
static const char *regions[]={"Forest","Ruins","Rivers","Snow","Streets","Garden","Coast","Courts","Crater"};
static int row;
static int special_cursor;
static bool boon_open;
static const char *special_names[]={"Heat Wave","Leaf Storm","Hydro Pump","Thunderbolt",
 "Venoshock","Metal Burst","Avalanche","Phantom Force","Tailwind","Electroweb",
 "Knock Off","Attack Order","Rollout","Circle Throw","Charm","Scale Shot"};
static int boon_damage(int id,int rank){
 int dmg=(id>=BOON_BASE?special_at_rank(id-BOON_BASE,rank):damage_at_rank(id,rank))+g.rank[POWER];
 return world.mode==MEGA?(dmg*(g.ticks<1800?108:120)+50)/100:dmg;
}
static void boon_view(GContext *c){
 // Card order follows the seven automatic moves, four stats and sixteen specials.
 static const char *text[CARDS][2]={
  {"Fires a flame at the","nearest enemy."},
  {"Whips a nearby foe","and others around it."},
  {"Fires a water jet at","the nearest enemy."},
  {"Zaps the nearest foe","with fast bolts."},
  {"Bursts around you,","hitting nearby foes."},
  {"Shocks every foe","in a close circle."},
  {"Drops rocks onto a","foe after a short delay."},
  {"Adds 2 to max HP","and heals up to 5 HP."},
  {"Adds 1 damage to","moves and specials."},
  {"Shortens automatic","move cooldowns."},
  {"Pulls XP drops in","from farther away."},
  {"Scorches every foe","within a wide circle."},
  {"Leaves orbit you and","strike three times."},
  {"A jet pierces foes","in a straight line."},
  {"Lightning jumps to","up to four enemies."},
  {"Splashes poison, then","hits the spot again."},
  {"After 3s, strikes back","harder if you took hits."},
  {"Ice blocks stop foes","and burst for damage."},
  {"Blink past a foe and","strike where you land."},
  {"Gusts repeatedly hit","and push foes away."},
  {"Links up to six foes","to share later hits."},
  {"Hits weak foes harder.","KOs chain to the next."},
  {"Six insects chase","and sting enemies."},
  {"A rolling rock grows","stronger with each hit."},
  {"Throws a smaller foe.","Landing hits others."},
  {"Turns up to 3 foes","against other enemies."},
  {"Fires eight scales.","Hits briefly shield you."}
 };
 int id=g.offers[g.choice],old=g.rank[id],rank=old+1;
 bool special=id>=BOON_BASE;
 char b[48];
 snprintf(b,sizeof b,"%s   %d/%d",special?"SPECIAL":id<HEALTH?"AUTO MOVE":"STAT",g.choice+1,g.offer_count);
 // The first three specials share the starter move order.
 int element=special && id>=BOON_BASE+THUNDERBOLT?E_NORMAL:move_element(special?id-BOON_BASE:id);
 if(element!=E_NORMAL)snprintf(b,sizeof b,"%s beats %s",types[element],types[strong_against(element)]);
 label(c,b,-81,SMALL,MINT);
 if(special)move_icon(c,id-BOON_BASE,-54,-72);
 label(c,special?special_names[id-BOON_BASE]:cards[id],-63,BIG,GColorWhite);
 label(c,text[id][0],-36,SMALL,GColorWhite);
 label(c,text[id][1],-21,SMALL,GColorWhite);
 if(old)snprintf(b,sizeof b,"Rank %d  >  %d",old,rank);
 else snprintf(b,sizeof b,"Unlock rank 1");
 label(c,b,0,SMALL,MINT);
 if(special || id<HEALTH){
  int dmg=boon_damage(id,rank);
  int delay=special?RECHARGE:cooldown_at_rank(id,rank);
  if(old)snprintf(b,sizeof b,"%d > %d dmg   %d.%ds",boon_damage(id,old),dmg,delay/10,delay%10);
  else snprintf(b,sizeof b,"%d dmg   %d.%ds",dmg,delay/10,delay%10);
 }else if(id==HEALTH)snprintf(b,sizeof b,"HP %d/%d  >  %d/%d",g.hp,g.maxhp,minval(g.hp+5,g.maxhp+2),g.maxhp+2);
 else if(id==POWER)snprintf(b,sizeof b,"Bonus  +%d  >  +%d",old,rank);
 else if(id==HASTE)snprintf(b,sizeof b,"Cooldown  -%d%% > -%d%%",old*5,rank*5);
 else snprintf(b,sizeof b,"Reach  %d > %d px",43+10*old,43+10*rank);
 label(c,b,15,SMALL,GOLD);
 box(c,-59,37,118,22,GOLD);
 label(c,"SELECT  Take",37,SMALL,GColorBlack);
 label(c,"UP/DN Compare    BACK List",63,FONT_KEY_GOTHIC_14_BOLD,GColorWhite);
}
static void lock_icon(GContext *c,int x,int y){
 box(c,x-3,y-5,7,6,GColorLightGray);
 box(c,x-2,y-4,5,4,SEA);
 box(c,x-5,y,11,7,GColorLightGray);
 box(c,x-1,y+2,2,3,SEA);
}
static void special_menu(GContext *c){
 static const char *info[]={"Hits nearby foes","Orbits you 3 times","Pierces a line","Chains to 4 foes",
  "Toxic splash","Counter in 3s","Ice wall","Blink and strike","Push foes back","Link up to 6",
  "Finish weak foes","Homing swarm","Growing rock","Hurl one foe","Turn 3 foes","Scales + guard"};
 char buf[40];
 int page=special_cursor/4;
 snprintf(buf,sizeof buf,"Specials   %d/%d",page+1,SPECIAL_COUNT/4);
 label(c,buf,-83,BIG,MINT);
 for(int i=page*4;i<(page+1)*4;i++){
  int y=-56+(i%4)*21;
  if(!has_special(i)){
   lock_icon(c,-55,y+10);
   label(c,special_names[i],y+1,SMALL,GColorLightGray);
   continue;
  }
  bool active=i==special_cursor;
  if(active)box(c,-68,y,136,21,GOLD);
  box(c,-66,y+1,22,19,SEA);
  move_icon(c,i,-55,y+10);
  label(c,special_names[i],y+1,SMALL,active?GColorBlack:GColorWhite);
  snprintf(buf,sizeof buf,"R%d",g.rank[BOON_BASE+i]);
  graphics_context_set_text_color(c,active?GColorBlack:MINT);
  graphics_draw_text(c,buf,fonts_get_system_font(SMALL),GRect(165,cy+y*cy/84+3,27,22),
                     GTextOverflowModeTrailingEllipsis,GTextAlignmentCenter,NULL);
 }
 int dmg=boon_damage(BOON_BASE+special_cursor,g.rank[BOON_BASE+special_cursor]);
 snprintf(buf,sizeof buf,"%s   %d dmg",info[special_cursor],dmg);
 label(c,buf,30,SMALL,MINT);
 if(g.special.cool)snprintf(buf,sizeof buf,"Recharge  %ds",(g.special.cool+9)/10);
 else snprintf(buf,sizeof buf,"%s",first_target(special_cursor)<0?"No target in range":"SELECT  Fire");
 label(c,buf,47,SMALL,GOLD);
 label(c,"UP / DOWN     BACK  Cancel",63,SMALL,GColorWhite);
}
static void special_hud(GContext *c,const char *stats){
 char buf[16];
 Special *s=&g.special;
 int y=cy+FIELD+3;
 graphics_context_set_text_color(c,GOLD);
 bool tight=strlen(stats)>17 || (g.warning && world.cast.count);
 graphics_draw_text(c,stats,fonts_get_system_font(tight?FONT_KEY_GOTHIC_14_BOLD:SMALL),GRect(5,y+(tight?2:0),137,21),
                    GTextOverflowModeTrailingEllipsis,GTextAlignmentLeft,NULL);
 if(!has_special(s->selected)){
  lock_icon(c,46,FIELD+13);
  graphics_context_set_text_color(c,GColorLightGray);
  graphics_draw_text(c,"Locked",fonts_get_system_font(FONT_KEY_GOTHIC_14_BOLD),
                     GRect(154,y+2,45,19),GTextOverflowModeTrailingEllipsis,GTextAlignmentCenter,NULL);
  return;
 }
 if(s->cool)snprintf(buf,sizeof buf,"%ds",(s->cool+9)/10);
 else snprintf(buf,sizeof buf,"Ready");
 // A small lightning badge stays in the footer, outside the field.
 GColor color=s->cool?GColorWhite:MINT;
 for(int i=0;i<6;i++){
  box(c,49-i/2,FIELD+8+i,5,1,color);
  box(c,50-i/2,FIELD+14+i,5-i/2,1,color);
 }
 graphics_context_set_text_color(c,color);
 graphics_draw_text(c,buf,fonts_get_system_font(SMALL),GRect(155,y,44,21),
                    GTextOverflowModeTrailingEllipsis,GTextAlignmentCenter,NULL);
}
static bool locked_map(void){
 return plan.mode==DAILY || plan.mode==RANDOM_RUN || plan.mode==CAVE ||
  plan.mode==RIFT || plan.mode==JUDGMENT || plan.mode==EXTRACT || plan.mode==SHORE;
}
static bool has_rift(void){
 return plan.mode==RIFT || plan.mode==CLASSIC || plan.mode==FUSION || plan.mode==MEGA ||
  plan.mode==EXTRACT || plan.mode==SHORE || plan.mode==RANDOM_RUN;
}
static void advance_row(void){
 do{row++;}while((row==1 && locked_map()) || (row==2 && !has_rift()) || (row==3 && plan.mode==DAILY));
}
static void change_plan(int dir){
 int *values[]={&plan.mode,&plan.region,&plan.type,&plan.hard};
 int bounds[]={MODES,13,18,4};
 if(row==4){
  if(plan.mode==MEGA)alternate_mega=!alternate_mega;
  else row=0;
  return;
 }
 int n=bounds[row];
 *values[row]=(*values[row]+dir+n)%n;
}
static void setup_view(GContext *c){
 char b[48];
 if(wear_prompt){
  label(c,modes[plan.mode],-83,SMALL,MINT);
  label(c,"How will you play?",-68,MID,GColorWhite);
  box(c,-64,wear_choice?-21:-44,128,22,GOLD);
  label(c,"Wrist Mode",-46,MID,wear_choice?GColorWhite:GColorBlack);
  label(c,"Off Wrist Mode",-23,MID,wear_choice?GColorBlack:GColorWhite);
  if(wear_choice){
   label(c,wear_lock==AUTO_TURN?"Sideways   Auto":side_name(wear_lock),1,SMALL,MINT);
   label(c,"Hold SELECT to change side",16,FONT_KEY_GOTHIC_14_BOLD,GColorWhite);
   snprintf(b,sizeof b,"Controls   %s",layout_names[selected_layout(true)]);
   label(c,b,31,SMALL,MINT);
   label(c,"Hold UP or DOWN to edit",46,FONT_KEY_GOTHIC_14_BOLD,GColorWhite);
  }else{
   label(c,"Upright display",3,SMALL,MINT);
   snprintf(b,sizeof b,"Controls   %s",layout_names[selected_layout(false)]);
   label(c,b,23,SMALL,MINT);
   label(c,"UP / DOWN  Choose",44,SMALL,GColorWhite);
  }
  label(c,"SELECT  Next    BACK  Edit",64,FONT_KEY_GOTHIC_14_BOLD,GOLD);
  return;
 }
 const char *map=plan.region==CYCLE?"Cycle biomes":scenes[plan.region].name;
 if(locked_map()){
  switch(plan.mode){
   case RIFT:map=scenes[TYPE_BASE+plan.type].name;break;
   case CAVE:map="Gloomy Graveyard";break;
   case JUDGMENT:map=scenes[RUINS].name;break;
   case EXTRACT:map="Drowned Vale";break;
   case SHORE:map="Shore";break;
   case DAILY:map=scenes[(((uint32_t)utc_day*2654435761u)>>8)%9].name;break;
   default:map="Random";
  }
 }
 int hard=plan.mode==DAILY?0:plan.hard;
 const char *steps[]={"1   MODE","2   REGION","3   RIFT TYPE","4   DIFFICULTY","READY"};
 label(c,steps[row],-82,SMALL,MINT);
 const char *values[]={modes[plan.mode],map,has_rift()?types[plan.type]:"No rifts",hard?"":"Standard"};
 for(int i=0;i<4;i++){
  int y=-62+i*23;
  if(row==i)box(c,-68,y,136,22,GOLD);
  if(i==3 && hard)snprintf(b,sizeof b,"Altar +%d",hard);
  else snprintf(b,sizeof b,"%s",values[i]);
  label(c,b,y+1,MID,row==i?GColorBlack:GColorWhite);
 }
 if(row==1 && plan.region<9)snprintf(b,sizeof b,"%s",regions[plan.region]);
 else if(row==2)snprintf(b,sizeof b,"%s",scenes[TYPE_BASE+plan.type].name);
 else if(row==3 && plan.mode==QUICK && hard==3)snprintf(b,sizeof b,"HP +26%% / Boss +30%%");
 else if(row==3 && plan.mode==RIFT)snprintf(b,sizeof b,"Boss HP  %d",160+16*hard);
 else if(row==3)snprintf(b,sizeof b,"+%d%% foes  +%d%% HP",hard*15,hard*10);
 else if(row==4 && plan.mode==MEGA)
  snprintf(b,sizeof b,"UP/DOWN  %s",alternate_mega?mega_names[partner_move(g.choice)]:names[g.choice]);
 else if(row==4 && plan.mode==DAILY)snprintf(b,sizeof b,"%s",names[(((uint32_t)utc_day*2654435761u)>>16)%PARTNERS]);
 else if(row==4 && hard)snprintf(b,sizeof b,"+%d%% HP  +%d%% coins",plan.mode==QUICK && hard==3?26:hard*10,hard*20);
 else snprintf(b,sizeof b,"%s",tips[plan.mode]);
 label(c,b,33,SMALL,MINT);
 label(c,row==4?"SELECT  Start":"UP / DOWN  Change",51,SMALL,GOLD);
 label(c,row==4?"BACK  Edit":"SELECT  Next",66,SMALL,GColorWhite);
}
static void scene_art(GContext *c,int id,int x,int y){
 static uint8_t cached[4][477],tags[4];
 // Each panel reuses one scenery tile and one rock. Reserve two other
 // slots for the altar, portal and treasure, even if all are in view.
 int slot=id<9?0:id==9?1:id==13?3:2;
 if(tags[slot]!=id+1){
  tags[slot]=0;
  if(resource_load_byte_range(resource_get_handle(RESOURCE_ID_SCENERY),477*id,cached[slot],477)!=477)return;
  tags[slot]=id+1;
 }
 paint(c,cached[slot],x,y,1);
}
static void marker(GContext *c,int x,int y,GColor color,int progress){
 box(c,x-7,y-7,15,15,SEA);
 box(c,x-5,y-5,11,11,color);box(c,x-3,y-3,7,7,SEA);
 box(c,x-1,y-1,3,3,color);
 if(progress)box(c,x-7,y+8,progress,2,GColorWhite);
}
static void landscape(GContext *c){
 const Scene *s=&scenes[world.map];
 GColor floor=(GColor){.argb=s->floor},accent=(GColor){.argb=s->accent};
 if(world.map<9){
  int light=world.elapsed/2400%3;
  if(light==1){floor.argb=(floor.argb&0xfc)|1;accent=GColorRajah;}
  if(light==2){floor.argb=0xc1+((s->floor>>2)&1)*4;accent=GColorDukeBlue;}
 }
 if(world.map==0 && !panels_open())meadow(c);
 else{
  box(c,-cx,-FIELD,2*cx,2*FIELD+1,floor);
  for(int i=0;i<52;i++){
   int x=(i*53+abs(world.col*17))%191-95,y=(i*31+i*i+abs(world.row*13))%173-86;
   box(c,x,y,2,1,accent);
   if(world.map==5)box(c,x+1,y-2,2,2,GColorMelon);
  }
  for(int i=0;i<6;i++){
   Block b=terrain[i];int x=b.x,y=b.y;
   if(i>=4){scene_art(c,9,x,y);continue;}
   static const uint8_t tile[]={0,1,3,4,5,6,8,0};
   if(s->prop==DEAD){
    GColor bark=(GColor){.argb=0xe5};
    GColor rim=(GColor){.argb=s->weather==FOG?0xeb:0xf9};
    box(c,x-5,y+10,11,2,GColorBlack);
    box(c,x-2,y-8,5,19,GColorBlack);
    box(c,x-1,y-7,3,17,bark);
    box(c,x-1,y-7,1,14,rim);
    for(int j=-1;j<=1;j+=2){
     fx_line(c,x+j,y+2,x+j*8,y-5,bark);
     fx_line(c,x+j,y+3,x+j*8,y-4,GColorBlack);
     fx_line(c,x+j*5,y-3,x+j*5,y-8+j*2,rim);
     fx_line(c,x+j*6,y-3,x+j*6,y-8+j*2,bark);
     fx_line(c,x+j,y+6,x+j*4,y+9,bark);
     box(c,x+j*8,y-6,1,2,rim);
    }
   }else{
    scene_art(c,world.map<9?world.map:tile[s->prop],x,y);
   }
  }
  if(s->water){
   int edge=terrain[6].x+terrain[6].w;
   int wy=terrain[6].y;
   int h=terrain[6].h;
   box(c,-cx,wy-h,cx+edge,2*h+1,(GColor){.argb=s->water});
   GColor foam=(s->water==0xf4)?GOLD:GColorWhite;
   for(int i=-1;i<=1;i++){
    int x=edge-16+(g.ticks/5+i*3+3)%7;
    box(c,x,wy+6*i,4,1,foam);box(c,x-1,wy+6*i+1,1,1,foam);
   }
  }
  for(int i=0;i<16 && s->weather;i++){
   int x=(i*61+g.ticks*(s->weather==SAND?3:1))%200-100;
   int y=(i*37+g.ticks*(s->weather==RAIN?6:1))%174-87;
   if(s->weather==FOG || s->weather==SAND){
    box(c,x,y,1+i%2,1+i%2,s->weather==SAND?(GColor){.argb=0xf9}:accent);
   }else if(s->weather==RAIN){
    box(c,x,y,1,2,GColorWhite);box(c,x-1,y+2,1,1,accent);
   }else box(c,x,y,2,2,s->weather==SUN?GOLD:GColorWhite);
  }
 }
 if(world.rift || world.judgment)return;
 if(panels_open()){
  for(int i=-1;i<=1;i+=2){
   fx_line(c,i*97,0,i*93,-4,MINT);fx_line(c,i*97,0,i*93,4,MINT);
   fx_line(c,0,i*86,-4,i*82,MINT);fx_line(c,0,i*86,4,i*82,MINT);
  }
 }
 if(world.mode==CAVE){
  for(int i=0;i<6;i++)if(!(world.candles&(1<<i))){
   int x=ring[i*5]*5/4,y=ring[(i*5+8)%32]*5/4;
   box(c,x-2,y,5,7,GColorWhite);box(c,x-1,y-4,3,5,GOLD);
  }
 }else if(expedition()){
  if(world.loot)scene_art(c,12,world.loot*25,0);
  if(pad_window())marker(c,0,55,MINT,world.hold*14/(pad_window()==5?80:50));
 }else if(world.mode!=DAILY && world.hard<3){
  int x=world.hard==1?-25:25,y=world.hard==2?52:-52;
  scene_art(c,world.altar?11:10,x,y);
  if(world.altar)box(c,x-7,y+8,world.altar*14/20,2,GOLD);
 }
 if(world.portal){
  graphics_context_set_stroke_color(c,GColorElectricBlue);
  graphics_draw_circle(c,GPoint(cx,cy-52),10+(g.ticks/3)%3);
  scene_art(c,13,0,-52);
 }
}
static void enemy_sprite(GContext *c,int i){
 int x=g.m[i].x,y=g.m[i].y;
 if(!on_screen(x,y)){
  int u=clamp_axis(x,96),v=clamp_axis(y,85);
  box(c,u-1,v-1,3,3,i?RED:GOLD);
  return;
 }
 int art=-1;
 if(i==0)art=boss_art();
 else if(world.judgment)art=12+i%18;
 else if(world.mode==CAVE){
  int sight=cave_floor()<4?67:cave_floor()<7?58:49;
  bool visible=distance_to(&g.m[i])<sight*sight;
  for(int j=0;j<6;j++)if(!(world.candles&(1<<j)) &&
   range2(x-ring[j*5]*5/4,y-ring[(j*5+8)%32]*5/4)<900)visible=true;
  if(!visible)return;
  art=31+2*minval(2,(cave_floor()-1)/2)+(g.kind[i]==5);
 }else if(world.map>0 && world.map<12)art=54+world.map+(g.kind[i]==5?12:0);
 draw_enemy_actor(c,i,art>=0?BASE_ACTORS+art:g.kind[i]);
}
#include "legend_view.h"
static void boss_warning(GContext *c){
 GColor color=g.warning<=5?RED:(g.warning/3)%2?GOLD:GColorWhite;
 int x=g.hazard_x,y=g.hazard_y;
 if(hazard()==1){
  for(int d=-52;d<=52;d+=52)for(int a=-10;a<=10;a+=20)box(c,x+d+a,-FIELD,2,2*FIELD,color);
 }else if(hazard()==2){
  for(int a=-13;a<=13;a+=26)box(c,-cx,y+a,2*cx,2,color);
 }else if(hazard()==3){
  for(int a=-16;a<=16;a+=32)fx_line(c,-99,x+y+99+a,99,x+y-99+a,color);
 }else{
  graphics_context_set_stroke_color(c,color);
  graphics_draw_circle(c,GPoint(cx+x,cy+y),16);
  graphics_draw_circle(c,GPoint(cx+x,cy+y),16*g.warning/world.windup);
 }
}
