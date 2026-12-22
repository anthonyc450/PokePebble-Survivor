#pragma once
// Fixed-size records keep the full moves12 pack out of the watch heap.
static const uint8_t sheet_first[]={12,15,17,20,23,25,27,29,31,33,37,39,42,44,45};
static const uint8_t move_sheet[]={0,1,2,3,4,5,7,8,9,10,12,13};
static const uint8_t *move_frame(int index){
 static uint8_t frames[2][258];
 static uint8_t tags[2];
 static int slot;
 for(int i=0;i<2;i++)if(tags[i]==index+1)return frames[i];
 slot^=1;
 tags[slot]=0;
 if(resource_load_byte_range(resource_get_handle(RESOURCE_ID_SPECIALS),258*index,frames[slot],258)!=258)return NULL;
 tags[slot]=index+1;
 return frames[slot];
}
static void move_icon(GContext *c,int id,int x,int y){
 const uint8_t *frame=id<VENOSHOCK?impact_art[id][1]:move_frame(id-VENOSHOCK);
 if(frame)paint(c,frame,x,y,1);
}
// The source art faces right. Rotate directed sprites in 45 degree steps.
static void sheet_fx(GContext *c,int sheet,int age,int x,int y,int dir,int size){
 if(abs(x)>125 || abs(y)>115)return;
 int start=sheet_first[sheet],count=sheet_first[sheet+1]-start;
 const uint8_t *f=move_frame(start+(age*8/10)%count);
 if(!f)return;
 int a=(dir+2)&28;
 if(a==8){paint(c,f,x,y,size);return;}
 int w=f[0],h=f[1],cs=ring[a],sn=-ring[(a+8)&31];
 int r=(w+h+1)/2;
 for(int j=-r;j<=r;j++)for(int i=-r;i<=r;i++){
  int u=i*cs+j*sn+44*w/2+22,v=j*cs-i*sn+44*h/2+22;
  if(u<0||v<0||u>=44*w||v>=44*h)continue;
  u/=44;v/=44;
  uint8_t color=f[2+v*w+u];
  if(color)box(c,x+i*size,y+j*size,size,size,(GColor){.argb=color});
 }
}
static void draw_pack(GContext *c){
 const Special *s=&g.special;
 int id=s->selected,age=special_life[id]-s->ttl;
 int sheet=move_sheet[id-VENOSHOCK],x=s->x[1],y=s->y[1];
 switch(id){
  case VENOSHOCK:
   for(int k=0;k<5;k++){
    GPoint p=radial(x,y,k*6,7+(age%6)*4);
    sheet_fx(c,sheet,age,p.x,p.y,8,1);
   }
   sheet_fx(c,sheet,age,x,y,8,2);
   break;
  case METAL_BURST:
   for(int i=0;i<12;i++){
    int a=i*32/12+age;
    GPoint p=radial(g.x,g.y,a,age<30?18:20+(age-30)*12);
    if(age>=30 || !(i%3))sheet_fx(c,sheet,age,p.x,p.y,a,1);
   }
   break;
  case AVALANCHE:
   for(int i=1;i<=s->links;i++)if(s->contacts[i-1]<3)
    sheet_fx(c,sheet,age,s->x[i],s->y[i],8,1);
   break;
  case PHANTOM_FORCE:
   if(age<6)sheet_fx(c,sheet,age,s->x[0],s->y[0],8,2);
   if(age>=3)sheet_fx(c,sheet,age-3,x,y,8,2);
   break;
  case TAILWIND:
   for(int d=(age*6)%24;d<150;d+=24)
    sheet_fx(c,sheet,age,s->x[0]+s->dx*d/44,s->y[0]+s->dy*d/44,s->angle,1);
   break;
  case ELECTROWEB:{
   int prev=-1;
   for(int i=0;i<COUNT;i++)if(s->mask&(1u<<i)){
    int u=g.m[i].x,v=g.m[i].y;
    if(prev>=0){
     int dx=u-g.m[prev].x,dy=v-g.m[prev].y;
     int n=1+(abs(dx)+abs(dy))/16,a=attack_angle(dx,dy);
     for(int j=0;j<n;j++)sheet_fx(c,6,age,u-dx*(2*j+1)/(2*n),v-dy*(2*j+1)/(2*n),a,1);
    }
    sheet_fx(c,sheet,age,u,v,8,2);prev=i;
   }
   break;
  }
  case KNOCK_OFF:
   for(int k=1;k<=s->links;k++)
    sheet_fx(c,sheet,age,s->x[k],s->y[k],s->angle,2);
   break;
  case ATTACK_ORDER:
   for(int k=1;k<=6;k++){
    GPoint p=radial(s->x[k],s->y[k],k*5+age*2,9);
    sheet_fx(c,sheet,age,p.x,p.y,k*5+age*2,1);
   }
   break;
  case ROLLOUT:sheet_fx(c,sheet,age,x,y,8,s->hits?2:1);break;
  case CIRCLE_THROW:
   if(s->ttl>4)sheet_fx(c,sheet,age,x-s->dx/3,y-s->dy/3,s->angle,2);
   else sheet_fx(c,11,4-s->ttl,x,y,8,2);
   break;
  case CHARM:
   for(int i=1;i<COUNT;i++)if(s->mask&(1u<<i))
    sheet_fx(c,sheet,age,g.m[i].x,g.m[i].y-13-(age/2)%4,8,1);
   break;
  case SCALE_SHOT:
   for(int i=0;i<8;i++)if(s->links&(1u<<i))
    sheet_fx(c,sheet,age,s->x[i+1],s->y[i+1],s->angle+i*4+age/5,1);
   break;
 }
}
