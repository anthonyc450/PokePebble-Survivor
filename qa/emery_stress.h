// Injected into a scratch Emery app by emery_stress.py. Never linked in the game.
static int frames,full,shown,masked,casts,low=999999,errors;
static int last,started,step_start,step_sum,step_max,draw_sum,draw_max;
static int gap_max,slow,slips,timed,overrun,miss,seen[3],moves[3],hot[3];
static int last_m,peak,low_start;
static bool done;
static int ms_now(void){
 time_t t;uint16_t ms;time_ms(&t,&ms);
 return ((int)(t%86400))*1000+ms;
}
static int since(int stamp,int then){return ((stamp%1000)-(then%1000)+1000)%1000;}
static void sample_heap(void){
 int k=(int)heap_bytes_free();
 if(k<low)low=k;
 if(k>peak)peak=k;
}
static void refill(void){
 for(int i=1;i<COUNT;i++){
  Mob *m=&g.m[i];
  if(!m->hp || (g.ticks+i*7)%58==0 || !on_screen(m->x,m->y)){
   if(!m->hp || !g.special.ttl || (g.special.selected!=CHARM && g.special.selected!=CIRCLE_THROW && g.special.selected!=AVALANCHE)){
    int a=(i*13+g.ticks/5)&31;
    int radius=36+(i*7)%43;
    int x=ring[a]*radius/44,y=ring[(a+8)&31]*radius/44;
    if(blocked(x,y)){x=i-12;y=48;}
    *m=(Mob){x,y,300};
    g.max_enemy[i]=300;g.kind[i]=i%2?3:5;g.rival[i]=(i<3?i:i+1)+1;
    if(g.rival[i]>25)g.rival[i]=1;
    g.rival_stage[i]=i%3;
    waypoint[i]=entry_cell(m);face_spawn(i);
   }
  }
 }
 for(int b=0;b<12;b++){
  if(g.bolts[b].ttl)continue;
  int j=(g.ticks+b*5)&31;
  g.bolts[b]=(Bolt){ring[j],ring[(j+8)&31],1+(b*7+g.ticks)%23,b%3==0?SHOCK:b%3==1?WATER:EMBER,3,12,0,0};
 }
 if(!g.shot_in.travel)g.shot_in=(EnemyShot){.x=0,.y=-69,.dy=69,.travel=1,.source=1,.element=(g.ticks/15)%18};
 for(int k=0;k<DROPS;k++){
  if(!g.gems[k].hp)g.gems[k]=(Mob){ring[k]*3/2,ring[(k+8)&31]*3/2,1};
 }
}
static void stress_draw(Layer *l,GContext *c){
 int t=ms_now();
 draw(l,c);
 if(!started || done)return;
 int d=since(ms_now(),t);
 draw_sum+=d;if(draw_max<d)draw_max=d;
 frames++;sample_heap();
 if(g.ticks==last_m)return;
 last_m=g.ticks;
 int k=view_turn+1,count=0;
 seen[k]++;hot[k]+=d;
 for(int b=0;b<12;b++)if(g.bolts[b].ttl)count++;
 if(live_count()==COUNT && count==12 && g.shot_in.travel)full++;
 if(g.special.ttl){shown|=1<<g.special.selected;moves[k]|=1<<g.special.selected;}
 if(!lit || !timer || g.mode!=RUN || cx!=100 || cy!=114 || g.hp<=0 || g.hp>g.maxhp)errors++;
 if(g.ticks%100==0 || g.ticks==1){
  int dt=(ms_now()-started+86400000)%86400000;
  APP_LOG(APP_LOG_LEVEL_INFO,"STAT %d %d %d %d %d %d %d %d %d %d %d %d",g.ticks,dt,frames,full,low,(int)heap_bytes_free(),errors,step_sum,step_max,draw_sum,draw_max,seen[k]);
  APP_LOG(APP_LOG_LEVEL_INFO,"GAPS %d %d %d %d %d %d %d %d %d %d %d %d",g.ticks,gap_max,slow,slips,timed,miss,casts,shown,qa_snd,qa_v1,qa_v2,overrun);
  draw_max=step_max=gap_max=0;
  if(dt>=1802000){
   APP_LOG(APP_LOG_LEVEL_INFO,"POSE %d %d %d %d %d %d %d %d %d",seen[0],seen[1],seen[2],hot[0],hot[1],hot[2],moves[0],moves[1],moves[2]);
   APP_LOG(APP_LOG_LEVEL_INFO,"FINISH %d %d %d %d %d %d %d %d",g.ticks,dt,masked,shown,errors,low_start,peak,low);
   done=true;
   if(timer)app_timer_cancel(timer);
   timer=NULL;stop_feedback();light_enable(false);
  }
 }
}
static void before_step(void){
 int now=ms_now();
 if(last){
  int gap=since(now,last);
  timed++;if(gap>gap_max)gap_max=gap;
  if(gap>110)slow++;
  if(gap>150)slips++;
  if(last_m!=g.ticks)miss++;
 }
 last=now;
 // Rotate after 60 seconds. Alternate injected tilt with upright wear.
 if(g.ticks%600==0){
  int pose=g.ticks/600%3;
  turn_lock=AUTO_TURN;
  set_wear(pose!=0);
  if(pose){
   AccelData data={.x=pose==1?930:-930};
   for(int i=0;i<5;i++)read_tilt(&data,1);
  }
  if(view_turn!=(pose==0?0:pose==1?-1:1))errors++;
 }
 g.hp=g.maxhp;g.xp=0;g.level_wait=10;
 int tick=g.ticks;
 if(tick%5==0)move_hero((tick/45)%2?4:-4,(tick/65)%2?3:-3);
 if(tick%50==0){
  int id=(tick/50)%SPECIAL_COUNT;g.special.cool=0;
  if(first_target(id)<0){g.m[1].x=g.x;g.m[1].y=g.y+((g.y>0)?-12:12);}
  if(fire_special(id)){special_feedback(id,g.landed);casts++;masked|=1<<id;}else errors++;
 }
 step_start=ms_now();
}
static void after_step(void){
 int t=since(ms_now(),step_start);
 step_sum+=t;if(t>step_max)step_max=t;
 if(g.mode!=RUN){errors++;APP_LOG(APP_LOG_LEVEL_ERROR,"STOP tick %d mode %d",g.ticks,g.mode);return;}
 refill();sample_heap();
 if(since(ms_now(),last)>100)overrun++;
}
static void stress_start(void *unused){
 srand(410);begin_run(3,(Plan){JUDGMENT,0,0,3},1);g.level=14;
 g.maxhp=g.hp=40;g.used=4;
 for(int i=0;i<4;i++){g.slots[i]=i;g.rank[i]=5;}
 for(int i=0;i<SPECIAL_COUNT;i++)g.rank[BOON_BASE+i]=5;
 volume=90;vibration=true;refill();sync_light();
 low_start=(int)heap_bytes_free();sample_heap();
 APP_LOG(APP_LOG_LEVEL_INFO,"BEGIN %d %d %d %d",cx,cy,low_start,(int)heap_bytes_used());
 started=ms_now();timer=app_timer_register(100,step,NULL);
}
