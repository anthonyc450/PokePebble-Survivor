#pragma once
// One 16-colour palette per source sheet followed by 16x16 packed frames.
// Read once per displayed frame, even when a cast has five impact points.
static const uint8_t *legend_frame(int fx,int age,const uint8_t **palette){
 static const uint8_t first[]={0,7,14,18,22,26,33,38};
 static uint8_t pal[16],pixels[128];
 static int last_fx=-1,last_frame=-1;
 int start=first[fx],frame=start+age%(first[fx+1]-start);
 ResHandle h=resource_get_handle(RESOURCE_ID_LEGEND_FX);
 if(last_fx!=fx){
  last_fx=-1;
  if(resource_load_byte_range(h,fx*16,pal,16)!=16)return NULL;
  last_fx=fx;
 }
 if(last_frame!=frame){
  last_frame=-1;
  if(resource_load_byte_range(h,112+frame*128,pixels,128)!=128)return NULL;
  last_frame=frame;
 }
 *palette=pal;
 return pixels;
}
static void legend_spark(GContext *c,int x,int y,int size,const uint8_t *pixels,const uint8_t *pal){
 if(!pixels || abs(x)>116 || abs(y)>105)return;
 for(int i=0;i<256;i++){
  int index=(pixels[i/2]>>(i%2?0:4))&15;
  if(index)box(c,x+(i%16-8)*size,y+(i/16-8)*size,size,size,(GColor){.argb=pal[index]});
 }
}
static void strike_outline(GContext *c,int kind,int x,int y,int r,GColor ink){
 if(kind==L_DISC){
  graphics_context_set_stroke_color(c,ink);
  graphics_draw_circle(c,GPoint(cx+x,cy+y),r);
 }else if(kind==L_GEM){
  for(int i=-1;i<=1;i+=2)for(int j=-1;j<=1;j+=2)fx_line(c,x+i*r,y,x,y+j*r,ink);
 }else for(int i=-r;i<=r;i+=2*r){
  if(kind==L_COLUMN)box(c,x+i,-FIELD,1,2*FIELD+1,ink);
  else if(kind==L_WAVE)box(c,-cx,y+i,2*cx,1,ink);
  else{
   int slope=kind==L_SLASH?-1:1;
   int b=y+i-slope*x;
   if(abs(b)<=cx+FIELD)fx_line(c,-cx,b-slope*cx,cx-1,b+slope*(cx-1),ink);
  }
 }
}
// A moving row of sparks distinguishes the dangerous side of parallel
// borders. Keep the centre of each lane anchored across panel boundaries.
static void lane_sparks(GContext *c,int kind,int x,int y,GColor ink){
 int phase=(world.windup-g.warning)*2;
 int anchor=kind==L_COLUMN?y:x;
 for(int p=-108+(anchor+phase+2400)%24;p<=100;p+=24){
  int u=kind==L_COLUMN?x:p,v=kind==L_COLUMN?p:y;
  if(kind==L_SLASH)v+=x-p;
  if(kind==L_BACKSLASH)v+=p-x;
  if(abs(u)>=cx || abs(v)>FIELD || (abs(u-x)<11 && abs(v-y)<11))continue;
  box(c,u-2,v-2,5,5,GColorBlack);
  box(c,u-1,v-1,3,3,ink);
  box(c,u,v,1,1,GColorWhite);
 }
}
static void legend_warning(GContext *c){
 const LegendCast *cast=&world.cast;
 int age=g.warning?world.windup-g.warning:7-cast->flash;
 const uint8_t *pal=NULL,*pixels=legend_frame(signatures[cast->id].fx,age,&pal);
 GColor ink=g.warning<=5?RED:(g.warning/3)%2?GOLD:GColorWhite;
 for(int i=0;i<cast->count;i++){
  const Strike *s=&cast->zone[i];
  int x=g.hazard_x+s->x,y=g.hazard_y+s->y;
  if(s->kind==L_COLUMN)y=g.hazard_y;
  if(s->kind==L_WAVE)x=g.hazard_x;
  if(g.warning){
   // The bright edge is the last dangerous pixel. Back it in black on
   // bright maps and pulse a second edge inside it in the final half-second.
   strike_outline(c,s->kind,x,y,s->r+1,GColorBlack);
   strike_outline(c,s->kind,x,y,s->r,ink);
   if(s->kind!=L_DISC && s->kind!=L_GEM)lane_sparks(c,s->kind,x,y,ink);
   if(g.warning<=5)strike_outline(c,s->kind,x,y,s->r-1,g.warning%2?GOLD:RED);
  }
  if(i==0 || s->x || s->y){
   bool small=s->kind==L_GEM || (s->kind==L_DISC && s->r<12);
   legend_spark(c,x,y,g.warning && small?1:2,pixels,pal);
  }
 }
}
