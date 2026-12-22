#include <assert.h>
#include <stdio.h>
#include "src/c/game.h"

// Fixed placement for behavior tests. special_test.c covers the actual boon draft.
static void setup(int id){
 begin_run(0,(Plan){QUICK,0,0,0},0);
 g.rank[BOON_BASE+id]=1;
 g.special.selected=id;
 g.max_enemy[1]=100;
 g.m[1]=(Mob){32,0,100};
}
static void advance(int n){while(n--)special_tick();}
int main(void){
 setup(VENOSHOCK);
 g.m[2]=(Mob){39,8,100};g.m[3]=(Mob){-60,10,100};
 assert(fire_special(VENOSHOCK) && g.m[2].hp==93);
 advance(6);assert(g.m[2].hp==89 && g.m[3].hp==100);
 setup(METAL_BURST);assert(fire_special(METAL_BURST));
 take_damage(2);advance(29);assert(g.m[1].hp==100);
 advance(1);assert(g.m[1].hp==85);
 setup(AVALANCHE);assert(fire_special(AVALANCHE));
 assert(g.special.links && special_holds(1) && g.m[1].hp==91);
 assert(special_holds(1) && g.m[1].hp==91);
 advance(25);assert(!special_holds(1));
 setup(PHANTOM_FORCE);assert(fire_special(PHANTOM_FORCE));
 advance(5);assert(!blocked(g.x,g.y) && g.x>32 && g.m[1].hp==87 && g.guard);
 setup(PHANTOM_FORCE);assert(fire_special(PHANTOM_FORCE));
 terrain[0].x=g.special.x[1];terrain[0].y=g.special.y[1];
 assert(blocked(g.special.x[1],g.special.y[1]));
 advance(5);assert(g.x==0 && g.y==0 && !blocked(g.x,g.y));
 setup(TAILWIND);assert(fire_special(TAILWIND));
 advance(5);assert(g.m[1].hp==98 && g.m[1].x>32 && !blocked(g.m[1].x,g.m[1].y));
 setup(ELECTROWEB);g.m[2]=(Mob){-50,0,100};assert(fire_special(ELECTROWEB));
 int hp=g.m[2].hp;hit(1,8);assert(g.m[2].hp==hp-2);
 hit(2,200);assert(!(g.special.mask&(1u<<2)));
 g.m[2]=(Mob){-50,0,100};hit(1,4);assert(g.m[2].hp==100);
 setup(KNOCK_OFF);g.m[1].hp=18;g.m[2]=(Mob){41,0,100};g.max_enemy[2]=100;
 assert(fire_special(KNOCK_OFF) && g.kills==1 && g.m[2].hp==90);
 setup(ATTACK_ORDER);assert(fire_special(ATTACK_ORDER));
 advance(12);assert(g.m[1].hp<100);
 setup(ROLLOUT);g.m[2]=(Mob){64,0,100};assert(fire_special(ROLLOUT));
 advance(9);assert(g.m[1].hp==90 && g.m[2].hp==88);
 setup(CIRCLE_THROW);assert(fire_special(CIRCLE_THROW) && special_holds(1));
 advance(10);assert(g.m[1].x>32 && g.m[1].hp==89 && !special_holds(1));
 setup(CHARM);g.m[0]=(Mob){50,0,100};
 assert(fire_special(CHARM) && special_holds(1) && !special_holds(0));
 advance(6);assert(g.m[0].hp==97);
 setup(SCALE_SHOT);assert(fire_special(SCALE_SHOT));
 advance(3);assert(g.m[1].hp==92 && g.guard);
 for(int i=VENOSHOCK;i<SPECIAL_COUNT;i++){
  setup(i);g.m[0]=g.m[1];g.m[1].hp=0;
  if(i==CHARM || i==CIRCLE_THROW)assert(!fire_special(i) && !g.special.cool);
  else assert(fire_special(i));
 }
 puts("12 move behaviors, target reuse, terrain and boss restrictions passed");
 for(int id=VENOSHOCK;id<SPECIAL_COUNT;id++)for(int a=0;a<32;a++){
  setup(id);
  g.m[1].x=ring[a];g.m[1].y=ring[(a+8)&31];
  assert(fire_special(id));
  for(int t=0;t<50;t++){
   special_tick();
   assert(!blocked(g.x,g.y));
   for(int j=0;j<8;j++)if(g.impacts[j].ttl)
    assert(g.impacts[j].kind==HEALTH+id);
  }
  assert(!g.special.ttl);
 }
 puts("384 directional casts passed");
}
