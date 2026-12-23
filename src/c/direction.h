#pragma once
// The first seven slots share the roster order used by art.h. The rest use
// world_art.py's encounter indices, including Mega partners and regional forms.
enum { BASE_ACTORS=7,EXTRA_START=BASE_ACTORS+78,EVOLVED_START=EXTRA_START+PARTNERS-4,
       ACTOR_COUNT=EVOLVED_START+EVOLVED_FORMS,
       ACTION_START=(BASE_ACTORS+PARTNERS-4)*15,PIKA_IDLE=ACTION_START+40,ATLAS_START=PIKA_IDLE+2 };
enum { WALK_A,WALK_B,SHOOT_POSE,MELEE_POSE,HURT_POSE };
typedef struct { uint8_t dir,pose; } FacingFrame;
static FacingFrame partner_frame(void){
#ifdef PBL_PLATFORM_EMERY
 const Special *s=&g.special;
 // These beams are anchored at their cast point for the whole effect.
 if(s->ttl && (s->selected==HYDRO_PUMP || s->selected==THUNDERBOLT)){
  return (FacingFrame){heading(s->x[1]-s->x[0],s->y[1]-s->y[0],g.cast_dir),SHOOT_POSE};
 }
#endif
 if(g.shot){
  bool melee=g.cast_move==VINE || g.cast_move==ROCK || g.cast_move==AURA;
#ifdef PBL_PLATFORM_EMERY
  melee|=g.cast_move==HEALTH+KNOCK_OFF || g.cast_move==HEALTH+CIRCLE_THROW ||
         g.cast_move==HEALTH+PHANTOM_FORCE;
#endif
  return (FacingFrame){g.cast_dir,melee?MELEE_POSE:SHOOT_POSE};
 }
 if(g.flash)return (FacingFrame){g.facing,HURT_POSE};
 return (FacingFrame){g.facing,g.moving?(g.ticks/2)%2:WALK_A};
}
static FacingFrame enemy_frame(int i){
 const EnemyPose *p=&g.poses[i];
#ifdef PBL_PLATFORM_EMERY
 const EnemyShot *shot=&g.shot_in;
 if(shot->charge && shot->source==i)
  return (FacingFrame){heading(shot->dx,shot->dy,p->facing),SHOOT_POSE};
#endif
 if(!i && g.warning)
  return (FacingFrame){heading(g.hazard_x-g.m[0].x,g.hazard_y-g.m[0].y,p->facing),SHOOT_POSE};
 if(p->attack)return (FacingFrame){p->aim,SHOOT_POSE};
 return (FacingFrame){p->facing,(g.ticks/2)%2};
}
#include "sprite_codes.h"
#ifdef PBL_PLATFORM_APLITE
#define ACTOR_BANK RESOURCE_ID_SMALL_ACTORS
#define EVOLVED_BANK RESOURCE_ID_SMALL_EVOLUTIONS
enum { BOSS_PIXELS=19 }; // Player sprites are up to 16 px.
#else
#define ACTOR_BANK RESOURCE_ID_ACTORS
#define EVOLVED_BANK RESOURCE_ID_EVOLUTIONS
enum { BOSS_PIXELS=25 }; // Player sprites are up to 21 px.
#endif
// Cache compressed frames, including references to identical poses.
#ifdef PBL_PLATFORM_EMERY
// Keep enough frames for a packed Time 2 arena without rereading the
// same poses from flash as opponents alternate walk and attack frames.
#define FRAME_SLOTS 96
#elif defined(PBL_PLATFORM_APLITE)
#define FRAME_SLOTS 2
#else
#define FRAME_SLOTS 8
#endif
typedef struct { uint16_t key,len;uint8_t data[360]; } PackedFrame;
static unsigned frame_offset(const uint8_t *p){
 return p[0]|(p[1]<<8)|(p[2]<<16);
}
static const PackedFrame *load_record(int bank,int index){
 static PackedFrame cache[FRAME_SLOTS];
 static unsigned cursor;
 unsigned key=(bank<<11)|(index+1);
 for(int i=0;i<FRAME_SLOTS;i++)if(cache[i].key==key)return &cache[i];
 uint8_t offsets[6];
 ResHandle handle=resource_get_handle(bank);
 PackedFrame *frame=&cache[cursor++%FRAME_SLOTS];
 frame->key=0;
 for(int pass=0;pass<2;pass++){
  if(resource_load_byte_range(handle,index*3,offsets,6)!=6)return NULL;
  unsigned start=frame_offset(offsets),len=frame_offset(offsets+3)-start;
  if(len<3 || len>sizeof frame->data)return NULL;
  if(resource_load_byte_range(handle,start,frame->data,len)!=len)return NULL;
  if(len==3){
   int ref=frame_offset(frame->data);
   if(ref>=index)return NULL;
   index=ref;
   continue;
  }
  frame->len=len;frame->key=key;
  return frame;
 }
 return NULL;
}
static const PackedFrame *load_pose(int actor,int pose,int row){
 if(pose>=MELEE_POSE){
  if(actor<3 || actor==6){
   int hero=actor==6?3:actor;
   return load_record(ACTOR_BANK,ACTION_START+hero*10+(pose-MELEE_POSE)*5+row);
  }
  pose=pose==HURT_POSE?WALK_A:SHOOT_POSE;
 }
 int offset=pose*5+row;
 if(actor>=EVOLVED_START)return load_record(EVOLVED_BANK,(actor-EVOLVED_START)*15+offset);
#ifdef PBL_PLATFORM_EMERY
 if(actor>=BASE_ACTORS && actor<EXTRA_START)
  return load_record(RESOURCE_ID_ENCOUNTERS,(actor-BASE_ACTORS)*15+offset);
#endif
 int slot=actor<BASE_ACTORS?actor:BASE_ACTORS+actor-EXTRA_START;
 return load_record(ACTOR_BANK,slot*15+offset);
}
// world_art.py emits one prefix code per pixel. Only the previous scanline
// is needed, and the current row replaces it in place.
typedef struct { int bit;uint8_t row[46]; } SpriteReader;
static bool read_sprite_row(SpriteReader *r,const PackedFrame *frame){
 const uint8_t *p=frame->data;
 int left=0,corner=0,bit=r->bit;
 for(int u=0;u<p[0];u++){
  int a=left,b=r->row[u];
  if(a==corner){a=b;b=left;}
  corner=r->row[u];
  int ctx=a==b?(a?1:0):!a?2:!b?3:4;
  int node=0;
  do{
   if(bit>=frame->len*8)return false;
   node=sprite_codes[ctx][node+((p[bit>>3]>>(7-(bit&7)))&1)];
   bit++;
  }while(node<128);
  int id=node==128?a:node==129?b:node-130;
  if(id>p[2])return false;
  r->row[u]=left=id;
 }
 r->bit=bit;
 return true;
}
// Positive scales are integer multiples. Only boss encounters fit to size.
enum { FIT_BOSS=0 };
static void draw_packed(GContext *c,const PackedFrame *frame,int x,int y,int scale,bool reflect){
 if(!frame)return;
 const uint8_t *p=frame->data;
 int w=p[0],h=p[1],n=p[2];
 if(!w || !h || w>46 || h>40 || !n || n>15 || n+3>=frame->len)return;
 const uint8_t *palette=p+2;
 SpriteReader r={.bit=(3+n)*8};
 int x0=0,y0=0;
 uint8_t edge[47];
 if(scale==FIT_BOSS){
  // A few downsampled poses still have transparent margins. Measure the
  // visible bounds without storing another sprite or changing its hitbox.
  int right=0,bottom=0;
  x0=w;y0=h;
  for(int j=0;j<h;j++){
   if(!read_sprite_row(&r,frame))return;
   for(int i=0;i<w;i++)if(r.row[i]){
    if(i<x0)x0=i;
    if(j<y0)y0=j;
    if(i>=right)right=i+1;
    bottom=j+1;
   }
  }
  if(!right)return;
  w=right-x0;h=bottom-y0;
  r=(SpriteReader){.bit=(3+n)*8};
  // One ratio for both axes. Mirror the final spans to keep left and
  // right poses exact reflections even when pixel widths differ.
  int side=w>h?w:h;
  for(int i=0;i<=side;i++)edge[i]=(i*BOSS_PIXELS+side/2)/side;
 }else{
  int side=w>h?w:h;
  for(int i=0;i<=side;i++)edge[i]=i*scale;
 }
 x-=edge[w]/2;y-=edge[h]/2;
 for(int j=0;j<y0+h;j++){
  if(!read_sprite_row(&r,frame))return;
  if(j<y0)continue;
  int v=j-y0;
  for(int u=0;u<w;u++){
   int id=r.row[u+x0];
   if(!id)continue;
#ifdef PBL_COLOR
   GColor ink=(GColor){.argb=palette[id]};
#else
   GColor ink=palette[id]==192?GColorBlack:GColorWhite;
#endif
   int dx=reflect?edge[w]-edge[u+1]:edge[u];
   box(c,x+dx,y+edge[v],edge[u+1]-edge[u],edge[v+1]-edge[v],ink);
  }
 }
}
static int roster_actor(int partner){
 return partner<3?partner:partner==3?6:EXTRA_START+partner-4;
}
static int form_actor(int partner,int stage){
 return stage?EVOLVED_START+form_index(partner,stage):roster_actor(partner);
}
static int enemy_actor(int i,int native){
 return g.rival[i]?form_actor(g.rival[i]-1,g.rival_stage[i]):native;
}
static void portrait(GContext *c,int actor,int x,int y,int scale){
 int phase=(g.ticks/4)%2;
 const PackedFrame *f;
 if(actor==6)f=load_record(ACTOR_BANK,PIKA_IDLE+phase);
 else if(actor>=EVOLVED_START || (actor>=BASE_ACTORS && actor<EXTRA_START))f=load_pose(actor,phase,0);
 else{
  int index=actor<2?1-actor:actor==2?2:3+actor-EXTRA_START;
  f=load_record(ACTOR_BANK,ATLAS_START+index);
 }
 draw_packed(c,f,x,y,scale,false);
}
static void draw_actor(GContext *c,int actor,int x,int y,FacingFrame f,int scale){
 // Positive rows are east-facing. Negative rows reflect the art only,
 // never the coordinates or any effect attached to an actor.
 static const int8_t rows[]={0,-2,4,2,1,-1,3,-3};
 int row=rows[f.dir];
 draw_packed(c,load_pose(actor,f.pose,abs(row)),x,y,scale,row<0);
}
// Keep one clear pixel next to the HUD. Use the same envelope throughout
// a walk or attack so a change of pose cannot shift the sprite's center.
static int boss_view_y(void){
 return clamp_axis(g.m[0].y,FIELD-1-BOSS_PIXELS/2);
}
static void draw_enemy_actor(GContext *c,int i,int native){
 // Slot zero is reserved for the active boss or miniboss in every mode.
 int x=g.m[i].x,y=g.m[i].y;
 if(!i){
  x=clamp_axis(x,cx-2-BOSS_PIXELS/2);
  y=boss_view_y();
 }
 draw_actor(c,enemy_actor(i,native),x,y,enemy_frame(i),i==0?FIT_BOSS:1);
}
#ifdef PBL_PLATFORM_EMERY
static bool alternate_mega;
#endif
static int partner_actor(void){
#ifdef PBL_PLATFORM_EMERY
 if(world.mode==MEGA && alternate_mega)return BASE_ACTORS+50+g.hero;
#endif
 return form_actor(g.partner,growth(g.level));
}
static void draw_partner(GContext *c){
 draw_actor(c,partner_actor(),g.x,g.y,partner_frame(),1);
}
