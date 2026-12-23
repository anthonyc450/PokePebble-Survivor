// Exercise the real spawn path and renderer, including reuse of the same slot.
#define main watch_main
#include "../src/c/reefguard.c"
#undef main

static const int rival_types[]={E_FIRE,E_GRASS,E_WATER};
static void verify_pool(int partner,int map){
 begin_run(partner,(Plan){QUICK,map,0,0},0);
 routes();
 uint32_t expected=((1u<<PARTNERS)-1u)&~(1u<<3)&~(1u<<partner);
 uint32_t seen=0;
 for(int cycle=0;cycle<2;cycle++){
  int rounds=0;
  do{
   spawn(1,rand()%32);
   assert(g.m[1].hp>0 && g.rival[1]);
   int p=g.rival[1]-1;
   assert(p<PARTNERS && p!=partner && p!=3);
   assert(!(seen&(1u<<p)));
   if(!rounds){
    if(map<8)assert((p<3?0:1+(p-4)/3)==map);
    if(map==FOREST)assert(partner_move(p)==VINE);
    if(map==VOLCANO)assert(partner_move(p)==EMBER);
   }
   seen|=1u<<p;
   assert(enemy_actor(1,g.kind[1])==roster_actor(p));
   assert(enemy_element(1)==rival_types[partner_move(p)]);
   // Use an open test lane for every species and verify the locked shot.
   g.m[1].x=55;g.m[1].y=0;
   assert(aim_enemy(1));
   assert(g.shot_in.element==rival_types[partner_move(p)] && g.shot_in.charge==12);
   assert(enemy_frame(1).dir==FACE_LEFT);
   hit(1,9999);assert(!g.m[1].hp && !g.shot_in.charge);
   spawn(1,rand()%32);
   assert(g.m[1].hp && !g.rival[1] && enemy_actor(1,g.kind[1])==g.kind[1]);
   hit(1,9999);
   assert(++rounds<=24);
  }while(g.rivals_left);
  assert(seen==expected);
  seen=0;
 }
}
static void verify_transitions(void){
 begin_run(3,(Plan){CLASSIC,1,0,0},0);
 routes();spawn(1,8);
 int who=g.rival[1];assert(who);
 uint32_t left=g.rivals_left;
 g.x=99;g.y=0;
 assert(cross_panel(1,0));
 assert(g.rival[1]==who && g.rivals_left==left);
 enter_rift(1);
 assert(!g.rival[0] && !g.rival[1] && live_count()==1 && enemy_element(0)==E_FIRE);
 leave_rift(false);
 assert(g.rival[1]==who && g.rivals_left==left && g.native_next);
 routes();spawn(0,0);
 assert(!g.rival[0] && g.native_next);
}
static void verify_daily(void){
 uint8_t sequence[96];
 for(int pass=0;pass<2;pass++){
  srand(25+pass);
  begin_run(pass,(Plan){DAILY,0,0,0},20200);
  routes();
  for(int i=0;i<96;i++){
   spawn(1,roll(32));assert(g.m[1].hp);
   if(pass)assert(sequence[i]==g.rival[1]);
   else sequence[i]=g.rival[1];
   hit(1,9999);
  }
 }
}
int main(void){
 for(int p=0;p<PARTNERS;p++)for(int map=0;map<12;map++)verify_pool(p,map);
 verify_transitions();verify_daily();
 puts("24 rival species, 25 partner choices, 12 maps, shot types, daily seeds, panels and rifts passed.");
}
