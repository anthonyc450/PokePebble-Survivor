// 4.4: keep boss pixels inside the arena and all notices away from the actors.
#define main watch_main
#include "../src/c/reefguard.c"
#undef main
static GContext ctx;

static void check_notices(void){
 int cases=0;
 for(int mode=0;mode<MODES;mode++){
  begin_run(3,(Plan){mode,0,0,0},20123);
  for(int boss=-90;boss<90;boss++){
   g.m[0]=(Mob){0,boss,100};
   for(int player=-90;player<90;player++){
    g.y=player;
    int top=notice_y(),bottom=top+NOTICE_H-1;
    assert(top>-FIELD && bottom<FIELD);
    assert(bottom+1<player-10 || top-1>player+10);
    assert(bottom+1<boss_view_y()-12 || top-1>boss_view_y()+12);
    cases++;
   }
  }
 }
 // A pursuer in a previous panel only has an edge marker.
 g.y=0;g.m[0]=(Mob){-101,-60,20};
 assert(notice_y()==NOTICE_TOP);
 g.m[0]=(Mob){0,-60,0};
 assert(notice_y()==NOTICE_TOP);
 // Initial Rift geometry used to put the title over Regigigas.
 begin_run(3,(Plan){RIFT,0,0,0},20123);
 assert(g.y==55 && g.m[0].y==-55 && notice_y()>g.y+10);
 printf("Checked %d vertical combinations in %d modes.\n",cases,MODES);
}
static void check_boss_frames(void){
 static const int pos[][2]={{-100,-90},{99,-90},{-100,89},{99,89},{0,80},{0,-85},{95,0},{-95,0}};
 begin_run(2,(Plan){QUICK,0,0,2},20123);
 static uint8_t expected[228][200];
 int cases=0;
 for(int art=-1;art<50;art++)for(int pose=0;pose<=SHOOT_POSE;pose++)for(int dir=0;dir<8;dir++){
  int actor=art<0?4:BASE_ACTORS+art;
  g.ticks=2*pose;
  g.poses[0]=(EnemyPose){dir,dir,pose==SHOOT_POSE};
  g.m[0]=(Mob){0,0,58};
  memset(framebuffer,0,sizeof framebuffer);
  draw_enemy_actor(&ctx,0,actor);
  uint8_t pixels[25][25];
  for(int j=0;j<25;j++)memcpy(pixels[j],&framebuffer[cy-12+j][cx-12],25);
  for(unsigned k=0;k<sizeof pos/sizeof *pos;k++){
   Mob original={pos[k][0],pos[k][1],58};
   g.m[0]=original;
   int x=cx+clamp_axis(original.x,86),y=cy+clamp_axis(original.y,76);
   memset(framebuffer,0,sizeof framebuffer);
   memset(expected,0,sizeof expected);
   draw_enemy_actor(&ctx,0,actor);
   for(int j=0;j<25;j++)memcpy(&expected[y-12+j][x-12],pixels[j],25);
   assert(!memcmp(expected,framebuffer,sizeof expected));
   assert(g.m[0].x==original.x && g.m[0].y==original.y && g.m[0].hp==original.hp);
   cases++;
  }
 }
 printf("Checked %d edge placements including both minibosses and all poses.\n",cases);
}
static void check_rotation(int turn){
 // Compare the actual sprite pixels after drawing the notice and rotating.
 view_turn=turn;cy=turn?100:114;
 begin_run(3,(Plan){RIFT,0,0,0},20123);
 for(int n=0;n<3;n++){
  g.m[0].y=n==0?-55:85;g.y=n==0?55:n==1?-74:0;
  memset(framebuffer,0,sizeof framebuffer);
  enemy_sprite(&ctx,0);draw_partner(&ctx);
  static uint8_t actors[228][200];
  memcpy(actors,framebuffer,sizeof actors);
  draw_notice(&ctx,"Legendary Rift",83,GOLD);
  if(turn)rotate_scene(&ctx);
  for(int y=0;y<2*cy;y++)for(int x=0;x<200;x++)if(actors[y][x]){
   int u=turn>0?199-y:turn<0?y:x,v=turn>0?14+x:turn<0?213-x:y;
   assert(framebuffer[v][u]==actors[y][x]);
  }
 }
}
int main(void){
 cx=100;cy=114;
 check_notices();
 check_boss_frames();
 for(int turn=-1;turn<=1;turn++)check_rotation(turn);
 puts("Notices clear actors in Wrist Mode and both sideways rotations.");
 return 0;
}
