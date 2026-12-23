// Exercise the same renderer, packed sheets and simulation as the watch.
#define main watch_main
#include "../src/c/reefguard.c"
#undef main
static GContext ctx;
static const int dx[]={0,-1,0,1,1,-1,1,-1};
static const int dy[]={1,0,-1,0,1,1,-1,-1};

static void verify_art(void){
 // Compare the pixels of both sides with the actual east-facing source
 // record. A mistaken direction table must fail even if both sides flip.
 static const int rows[]={0,2,4,2,1,1,3,3};
 for(int actor=0;actor<ACTOR_COUNT;actor++){
  for(int pose=0;pose<(actor<BASE_ACTORS?5:3);pose++){
   for(int dir=0;dir<8;dir++){
    assert(heading(dx[dir],dy[dir],FACE_DOWN)==dir);
    const PackedFrame *f=load_pose(actor,pose,rows[dir]);
    assert(f && f->len>=5);
    int w=f->data[0],h=f->data[1],count=0;
    memset(framebuffer,0,sizeof framebuffer);
    draw_packed(&ctx,f,0,0,1,false);
    uint8_t expected[24*24];
    assert(w*h<=sizeof expected);
    for(int k=0;k<w*h;k++)expected[k]=framebuffer[cy-h/2+k/w][cx-w/2+k%w];
    memset(framebuffer,0,sizeof framebuffer);
    draw_actor(&ctx,actor,0,0,(FacingFrame){dir,pose},1);
    for(int k=0;k<w*h;k++)count+=framebuffer[cy-h/2+k/w][cx-w/2+k%w]!=0;
    assert(count>3);
    for(int k=0;k<w*h;k++){
     int u=k%w,pos=cx-w/2+(dx[dir]<0?w-1-u:u);
     assert(framebuffer[cy-h/2+k/w][pos]==expected[k]);
    }
   }
  }
 }
 printf("All %d actor slots passed pixel comparisons in eight directions.\n",ACTOR_COUNT);
}
static void verify_boss_size(void){
 // Render the same artwork in both roles. Reconstruct the enlarged image
 // by sampling the original at output pixel centers, including reflection.
 static const int rows[]={0,2,4,2,1,1,3,3};
 begin_run(3,(Plan){QUICK,0,0,0},0);
 g.m[0]=g.m[1]=(Mob){-7,4,100};
 assert(BOSS_PIXELS==25);
 for(int art=-1;art<50;art++){
  int actor=art<0?4:BASE_ACTORS+art;
  for(int pose=WALK_A;pose<=SHOOT_POSE;pose++)for(int dir=0;dir<8;dir++){
   g.ticks=2*pose;
   g.poses[0]=g.poses[1]=(EnemyPose){dir,dir,pose==SHOOT_POSE};
   const PackedFrame *frame=load_pose(actor,pose,rows[dir]);
   assert(frame);
   int x=cx+g.m[0].x,y=cy+g.m[0].y;
   memset(framebuffer,0,sizeof framebuffer);
   draw_enemy_actor(&ctx,1,actor);
   int left=11,right=-11,top=11,bottom=-11;
   for(int j=-11;j<=11;j++)for(int i=-11;i<=11;i++)if(framebuffer[y+j][x+i]){
    if(i<left)left=i;
    if(i>right)right=i;
    if(j<top)top=j;
    if(j>bottom)bottom=j;
   }
   int w=right-left+1,h=bottom-top+1,side=w>h?w:h;
   assert(w>0 && h>0 && w<=frame->data[0] && h<=frame->data[1] && side<=21);
   int width=(w*BOSS_PIXELS+side/2)/side,height=(h*BOSS_PIXELS+side/2)/side;
   uint8_t ordinary[21][21];
   for(int v=0;v<h;v++)memcpy(ordinary[v],&framebuffer[y+top+v][x+left],w);
   memset(framebuffer,0,sizeof framebuffer);
   draw_enemy_actor(&ctx,0,actor);
   for(int v=-1;v<=height;v++)for(int u=-1;u<=width;u++){
    uint8_t expected=0;
    if(u>=0 && v>=0 && u<width && v<height){
     int col=dx[dir]<0?width-1-u:u;
     int sx=((2*col+1)*side-1)/(2*BOSS_PIXELS),sy=((2*v+1)*side-1)/(2*BOSS_PIXELS);
     expected=ordinary[sy][dx[dir]<0?w-1-sx:sx];
    }
    assert(framebuffer[y-height/2+v][x-width/2+u]==expected);
   }
  }
 }
 puts("Boss scale, original mob size, centering and facing passed for 51 sprite sets.");
}
static void verify_modes(void){
 for(int hero=0;hero<PARTNERS;hero++){
  g=(Game){.mode=PICK,.choice=hero};
  plan=(Plan){.mode=MEGA};
  press(BUTTON_ID_SELECT,NULL);
  assert(!alternate_mega);
  row=4;
  begin_run(hero,plan,0);
  assert(partner_actor()==roster_actor(hero));
  change_plan(1);assert(partner_actor()==BASE_ACTORS+50+partner_move(hero));
  change_plan(-1);assert(partner_actor()==roster_actor(hero));
 }
 for(int mode=0;mode<MODES;mode++)for(int hero=0;hero<PARTNERS;hero++){
  for(int dir=0;dir<4;dir++){
   begin_run(hero,(Plan){mode,0,0,0},123);
   assert(g.partner>=0 && g.partner<PARTNERS);
   if(mode!=RANDOM_RUN && mode!=DAILY)assert(g.partner==hero);
   assert(g.hero==partner_move(g.partner) && g.slots[0]==g.hero);
   move_hero(dx[dir]*4,dy[dir]*4);
   assert(g.moving && partner_frame().dir==dir);
   g.flash=3;
   assert(partner_frame().dir==dir);
   for(int turn=-1;turn<=1;turn++){
    cx=100;cy=turn?100:114;view_turn=turn;
    memset(framebuffer,0,sizeof framebuffer);
    draw_partner(&ctx);
    int x=cx+g.x,y=cy+g.y;
    uint8_t pixels[24][24];
    for(int j=0;j<24;j++)memcpy(pixels[j],&framebuffer[y-12+j][x-12],24);
    if(turn)rotate_scene(&ctx);
    for(int j=0;j<24;j++)for(int i=0;i<24;i++){
     int u=x-12+i,v=y-12+j;
     int xx=turn>0?199-v:turn<0?v:u,yy=turn>0?14+u:turn<0?213-u:v;
     assert(framebuffer[yy][xx]==pixels[j][i]);
    }
   }
   // Cast opposite to a movement input even during the hurt animation.
   g.m[1]=(Mob){g.x-dx[dir]*20,g.y-dy[dir]*20,500};g.rank[EMBER]=1;
   cast(EMBER);
   assert(partner_frame().dir==(dir+2)%4 && partner_frame().pose==SHOOT_POSE);
   g.shot=0;g.flash=0;
   assert(partner_frame().dir==(dir+2)%4);
   move_hero(dx[dir]*4,dy[dir]*4);
   assert(partner_frame().dir==dir);
  }
 }
 view_turn=0;cy=114;
 puts("13 modes, all roster choices, both sideways orientations and upright passed.");
}
static void verify_aim(void){
 for(int dir=0;dir<8;dir++)for(int k=0;k<HEALTH+SPECIAL_COUNT;k++){
  begin_run(2,(Plan){QUICK,0,0,0},0);
  g.m[1]=(Mob){dx[dir]*20,dy[dir]*20,500};g.max_enemy[1]=500;
  if(k<HEALTH){g.rank[k]=1;cast(k);}
  else{
   int id=k-HEALTH;
   g.rank[BOON_BASE+id]=1;
   assert(fire_special(id));
   if(id==HYDRO_PUMP || id==THUNDERBOLT){
    g.shot=0;g.facing=(dir+2)%4;
    assert(partner_frame().dir==dir);
   }
  }
  assert(partner_frame().dir==dir);
 }
 begin_run(2,(Plan){QUICK,0,0,0},0);
 g.m[1]=(Mob){-10,0,100};g.max_enemy[1]=100;
 g.m[2]=(Mob){40,0,30};g.max_enemy[2]=100;
 g.rank[BOON_BASE+KNOCK_OFF]=1;assert(fire_special(KNOCK_OFF));
 assert(partner_frame().dir==FACE_RIGHT);
 puts("Seven basic moves, sixteen specials and Knock Off target selection passed.");
}
static void verify_enemies(void){
 begin_run(0,(Plan){QUICK,0,0,0},0);
 g.m[1]=(Mob){-60,0,40};g.kind[1]=5;face_spawn(1);
 assert(enemy_frame(1).dir==FACE_RIGHT);
 // A detour away from the player must use the step, not the chase vector.
 g.m[1].x--;face_step(1,-60,0);assert(enemy_frame(1).dir==FACE_LEFT);
 g.m[1].y++;face_step(1,-61,0);assert(enemy_frame(1).dir==FACE_DOWN);
 assert(aim_enemy(1));g.y=-65;
 assert(enemy_frame(1).dir==FACE_RIGHT);
 while(g.shot_in.charge)enemy_shots();
 assert(enemy_frame(1).dir==FACE_RIGHT && enemy_frame(1).pose==SHOOT_POSE);
 face_spawn(1);assert(!g.poses[1].attack && enemy_frame(1).dir==FACE_UR);
 g.m[0]=(Mob){0,0,40};g.warning=5;g.hazard_x=-40;g.hazard_y=0;
 assert(enemy_frame(0).dir==FACE_LEFT);
 begin_run(0,(Plan){CLASSIC,0,0,0},0);
 g.x=98;g.y=0;move_hero(4,0);
 assert(world.col==1 && g.x<0 && partner_frame().dir==FACE_RIGHT);
 puts("Detours, locked ranged aim, releases, respawning, hazards and panel crossings passed.");
}
static void verify_roster(void){
 g=(Game){.mode=PICK};plan=(Plan){.mode=QUICK};
 for(int i=0;i<PARTNERS;i++){
  assert(g.choice==i);
  draw(NULL,&ctx);
  press(BUTTON_ID_SELECT,NULL);
  while(g.mode==SETUP)press(BUTTON_ID_SELECT,NULL);
  assert(g.mode==RUN && g.partner==i && partner_actor()==roster_actor(i));
  press(BUTTON_ID_BACK,NULL);press(BUTTON_ID_BACK,NULL);
  assert(g.mode==PICK && g.choice==i);
  press(BUTTON_ID_DOWN,NULL);
 }
 assert(g.choice==CREDITS_ITEM);press(BUTTON_ID_DOWN,NULL);
 assert(g.choice==SETTINGS_ITEM);press(BUTTON_ID_DOWN,NULL);
 assert(g.choice==LAB_ITEM);press(BUTTON_ID_SELECT,NULL);
 wallet=10000;
 for(int i=0;i<PARTNERS;i++){
  int partner=g.choice;
  assert(!training[partner]);
  press(BUTTON_ID_SELECT,NULL);
  assert(training[partner]==1 && persist_read_int(11+partner)==1);
  press(BUTTON_ID_DOWN,NULL);
 }
 press(BUTTON_ID_BACK,NULL);press(BUTTON_ID_DOWN,NULL);
 hold(BUTTON_ID_DOWN,NULL);assert(g.choice==3);
 hold(BUTTON_ID_UP,NULL);assert(settings);press(BUTTON_ID_BACK,NULL);
 puts("25 selections, run exits, Lab saves, roster shortcuts and settings passed.");
}
int main(void){
 cx=100;cy=114;g.mode=RUN;
 verify_art();verify_boss_size();verify_modes();verify_aim();verify_enemies();verify_roster();
 return 0;
}
