#pragma once
// A rift suspends the region, including drops, enemy routes and all cooldowns.
static Game suspended;
static World previous;
static int old_routes[COUNT];
static void clear_field(void){
 memset(g.poses,0,sizeof g.poses);
 memset(g.rival,0,sizeof g.rival);
 memset(g.rival_stage,0,sizeof g.rival_stage);
 g.shot=g.moving=0;
 g.shot_in=(EnemyShot){.wait=35};
 g.special.ttl=0;g.special.miss=0;g.special.locked_hint=0;
 memset(g.m,0,sizeof g.m);memset(g.bolts,0,sizeof g.bolts);
 memset(g.impacts,0,sizeof g.impacts);memset(g.bursts,0,sizeof g.bursts);
 memset(g.gems,0,sizeof g.gems);g.meteor=0;g.warning=0;
}
static void boss_at(int hp){
 g.rival[0]=g.rival_stage[0]=0;
 g.m[0]=(Mob){0,g.y>0?-55:55,enemy_health(hp)};
 face_spawn(0);
 g.kind[0]=4;g.max_enemy[0]=g.boss_hp=g.m[0].hp;reset_boss();
}
static void enter_rift(int type){
 if(world.mode!=RIFT){
  suspended=g;previous=world;
  memcpy(old_routes,waypoint,sizeof waypoint);
 }
 clear_field();g.x=0;g.y=55;world.rift=1200;
 world.pattern=type%4;map_load(TYPE_BASE+type);
 boss_at(world.mode==RIFT?160:105+20*difficulty_tier());
}
static void leave_rift(bool won){
 if(world.mode==RIFT){g.mode=won?WON:LOST;return;}
 int hp=g.hp;
 Special special=g.special;
 // Overflow XP can trigger a level while inside a temporary rift.
 // Keep the same form and choices when restoring the suspended field.
 suspended.level=g.level;suspended.xp=g.xp;suspended.level_wait=g.level_wait;
 suspended.maxhp=g.maxhp;suspended.used=g.used;
 memcpy(suspended.slots,g.slots,sizeof g.slots);
 memcpy(suspended.rank,g.rank,sizeof g.rank);
 g=suspended;world=previous;world.portal=0;
 g.special=special;g.special.ttl=0;g.special.miss=0;
 memcpy(waypoint,old_routes,sizeof waypoint);map_load(world.map);
 g.hp=hp>g.maxhp/3?hp:g.maxhp/3;g.guard=20;
 if(won){
  if(expedition())g.coins+=60;
  else{reward(30);g.xp+=10;}
 }
}
static void judgment(void){
 clear_field();world.judgment=true;world.phase=0;world.pattern=0;
 g.finale=false;map_load(RUINS);boss_at(9999);
}
static void begin_run(int partner,Plan choice,int day){
 if(choice.mode==DAILY){
  uint32_t key=(uint32_t)day*2654435761u;
  partner=(key>>16)%PARTNERS;choice.region=(key>>8)%9;
  choice.type=key%18;choice.hard=0;
 }else if(choice.mode==RANDOM_RUN){partner=rand()%PARTNERS;choice.region=rand()%9;}
 start(partner);
 int hero=g.hero;
 world.mode=choice.mode;world.seed=day+1u;world.hard=choice.hard;world.travel=true;
 world.type=choice.type;world.cycling=choice.region==CYCLE;
 world.home=world.cycling?FOREST:choice.region;
 if(choice.mode==DAILY || choice.mode==CAVE){
  g.maxhp-=training[partner];g.hp=g.maxhp;
 }
 if(choice.mode==MEGA){
  g.maxhp=g.hp=(g.maxhp*12+5)/10;g.rank[hero]=3;
  g.slots[1]=hero==3?AURA:hero==2?BUBBLE:ROCK;
  g.rank[g.slots[1]]=2;g.used=2;
 }
 if(choice.mode==FUSION){
  int second=(hero+1)%4;
  g.slots[1]=second;g.rank[second]=1;g.used=2;
 }
 if(choice.mode==CAVE){world.home=25;world.remaining=10;}
 if(expedition()){world.home=choice.mode==SHORE?6:2;world.loot=1;}
 map_load(world.home);
 if(choice.mode==RIFT){
  // Even the lightest starter can survive three standard contact hits.
  if(hero==SHOCK){g.maxhp++;g.hp++;}
  enter_rift(choice.type);
 }
 if(choice.mode==JUDGMENT)judgment();
}
static int live_count(void){
 int n=0;
 for(int i=0;i<COUNT;i++)n+=g.m[i].hp!=0;
 return n;
}
static void pack(int count,int direction){
 for(int i=1;i<COUNT && count>0;i++){
  if(g.m[i].hp)continue;
  spawn(i,direction);direction=(direction+2)%32;
  if(g.m[i].hp){count--;if(world.mode==CAVE)world.remaining--;}
 }
}
static void populate(int tier,bool surge){
 if(g.spawn_in>0){g.spawn_in--;return;}
 tier=minval(6,tier);
 int gap=surge?18-tier:12-tier;
 if(world.mode==CLASSIC || world.mode==DAILY || world.mode==RANDOM_RUN){
  if(world.elapsed<750)gap=gap*6/5;
 }
 if(g.finale)gap=13;
 g.spawn_in=gap*100/(100+15*world.hard)-1;
 bool pair=world.mode==QUICK && !g.finale && !surge && g.ticks%100<10;
 pack(surge?3:pair?2:1,roll(32));
}
static int pad_window(void){
 const int times[]={180,420,660,900,1080};
 for(int i=0;i<5;i++){
  int t=world.elapsed-times[i]*10;
  if(t>=0 && t<(i==4?600:450))return i+1;
 }
 return 0;
}
static void expedition_tick(void){
 if(world.elapsed>=12300){g.mode=LOST;g.coins=0;return;}
 if(world.loot && range2(g.x-world.loot*25,g.y)<144 && world.remaining<12){
  g.coins+=10+5*(world.remaining%4);world.remaining++;world.loot=0;
 }
 if(!world.loot && world.remaining<12 && world.elapsed%120==0)
  world.loot=world.remaining%2?-1:1;
 if(pad_window() && range2(g.x,g.y-55)<169){
  if(++world.hold>=(pad_window()==5?80:50)){g.mode=WON;return;}
 }else world.hold=0;
}
static void cave_tick(void){
 if(world.elapsed>=35400){g.mode=LOST;return;}
 for(int i=0;i<6;i++){
  int x=ring[i*5]*5/4,y=ring[(i*5+8)%32]*5/4;
  if(!(world.candles&(1<<i)) && range2(x-g.x,y-g.y)<196){
   world.candles|=1<<i;
   g.hp=minval(g.maxhp,g.hp+(g.maxhp*15+99)/100);
  }
 }
 if(world.remaining>0){
  if(++world.phase%7==1)pack(1,roll(32));
  return;
 }
 if(live_count() && (g.wave%3==0 || world.phase<750)){world.phase++;return;}
 if(g.wave%3==0 && ++world.wait<50)return;
 g.wave++;world.phase=0;world.wait=0;
 if(g.wave%3==1)world.candles=0;
 world.remaining=minval(40,10+3*(cave_floor()-1));
 if(g.wave%3==0){
  boss_at((60+35*cave_floor())*(cave_floor()==7?2:1));world.remaining=6;
 }
}
static void landmarks(void){
 if(world.hard<3 && world.mode!=DAILY && !expedition()){
  int x=world.hard==1?-25:25,y=world.hard==2?52:-52;
  if(range2(g.x-x,g.y-y)<=100){
   if(++world.altar>=20){world.hard++;world.altar=0;reward(5);g.hp=minval(g.maxhp,g.hp+1);}
  }else world.altar=0;
 }
 if(world.mode==DAILY || world.mode==QUICK || world.mode==ENDLESS || world.mode==TRAINING || g.finale)return;
 if(world.elapsed>=750 && world.elapsed<16800 && world.elapsed%300==0 && !world.portal && !g.m[0].hp){
  if(roll(5)<=world.round){world.portal=450;world.round=0;}
  else world.round++;
 }
 if(world.portal){
  world.portal--;
  if(range2(g.x,g.y+52)<=100)enter_rift(world.type);
 }
}
// Returning false delegates the original short session to the quick-play clock.
static bool world_tick(void){
 if(world.slide)world.slide--;
 if(world.rift){
  if(!g.m[0].hp || --world.rift==0)leave_rift(!g.m[0].hp);
  return true;
 }
 world.elapsed++;
 if(world.judgment){
  world.phase++;
  // A fresh survival run starts at level one. Preserve the faster
  // late-game summons when Judgment closes a long run.
  bool standalone=world.mode==JUDGMENT;
  if(standalone && world.phase%10==0)g.xp++;
  // Help short survival runs reach both growth milestones. The bonus
  // ends at level ten and never applies to a long run's final phase.
  if(standalone && g.level<10 && world.phase%40==0)g.xp++;
  int interval=standalone?65-7*world.hard:45;
  if(world.phase%interval==1 && live_count()<7){
   for(int i=1;i<COUNT;i++)if(!g.m[i].hp){
    spawn(i,roll(32));
    if(!g.m[i].hp)break;
    int base=standalone?12+minval(1800,world.phase/15):35+minval(1800,world.phase/5);
    g.max_enemy[i]=g.m[i].hp=enemy_health(base+g.rival_stage[i]);
    break;
   }
  }
  return true;
 }
 if(world.mode==CAVE){cave_tick();return true;}
 if(world.cycling && world.elapsed%2400==0){map_load(FOREST+world.elapsed/2400%3);routes();}
 if(expedition()){expedition_tick();if(g.mode!=RUN)return true;}
 landmarks();
 if(world.rift)return true;
 if(world.mode==QUICK){
  if(!g.finale && g.wave==WAVES && g.ticks%WAVE_TICKS==0){
   clear_field();world.travel=false;map_load(world.map);routes();
  }
  return false;
 }
 if(world.mode==ENDLESS){
  if(world.phase>=600){
   if(live_count())return true;
   world.phase=0;g.wave++;g.spawn_in=0;
   if(g.wave%5==0)boss_at(100+minval(600,g.wave*5));
  }
  world.phase++;populate(difficulty_tier(),world.phase>=540);return true;
 }
 g.wave=difficulty_tier();
 if(!expedition() && world.elapsed>=18000){
  if(!g.finale){
   if((world.mode==CLASSIC || world.mode==RANDOM_RUN) && world.map<4){
    clear_field();world.pattern=world.map;g.finale=true;boss_at(900);
   }else judgment();
  }
  return true;
 }
 if(world.elapsed%1800==0 && !g.m[0].hp)boss_at(85+world.elapsed/36);
 populate(g.wave,world.elapsed%600>=540);
 return true;
}
