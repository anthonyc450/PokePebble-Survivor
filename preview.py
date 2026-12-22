"""Build an emulator-only visual fixture. Never modifies the release source."""
from pathlib import Path
import json,shutil,sys
d=Path("build/preview")
d.mkdir(parents=True,exist_ok=True)
shutil.copytree("src/c",d/"src/c",dirs_exist_ok=True)
shutil.copytree("resources",d/"resources",dirs_exist_ok=True)
shutil.copy("wscript",d)
p=json.loads(Path("package.json").read_text(encoding="utf-8-sig"))
p["pebble"].update(uuid="facaebb8-3468-4fc5-8e0e-cc4d3044a821",displayName="Move Preview",targetPlatforms=["emery"])
(d/"package.json").write_text(json.dumps(p))
f=d/"src/c/reefguard.c"
s=f.read_text()
a=s.index("static void step(void *ctx){")
b=s.index("static void press(",a)
if "--ranged" in sys.argv:
    # Demonstrate wild shots in isolation. A hit and a two-tap dodge alternate.
    s=s[:a]+"""static void step(void *ctx){
 static const char *labels[]={"Zubat   Poison","Fletchling   Flying","Smoliv   Grass","Numel   Fire","Geodude   Rock"};
 static const int maps[]={0,5,8,VOLCANO,CRYSTAL};
 int n=seq/50%5,t=seq%50;
 if(!t){
  begin_run(n%4,(Plan){QUICK,maps[n],0,0},0);
  shot_name=labels[n];g.x=-55;g.y=0;g.used=0;
  g.kind[1]=n==4?3:5;
  g.m[1]=(Mob){60,0,35};g.max_enemy[1]=35;
  aim_enemy(1);
 }else{
  if(g.guard)g.guard--;
  if(g.flash)g.flash--;
  if(g.moving)g.moving--;
  if(n%2 && (t==28 || t==31))move_hero(0,-10);
  enemy_shots();
 }
 g.ticks=90+t;seq++;
 layer_mark_dirty(layer);
 timer=app_timer_register(100,step,NULL);
}
"""+s[b:]
    s=s.replace("static int page;","static int page,seq; static const char *shot_name;")
    s=s.replace(" ButtonId b=click_recognizer_get_button_id(ref);"," if(!seq){light_enable(true);step(NULL);return;}\n ButtonId b=click_recognizer_get_button_id(ref);")
    s=s.replace("label(c,buf,-cy,SMALL,GColorWhite);","label(c,shot_name,-cy,SMALL,GColorWhite);")
    f.write_text(s)
    sys.exit()
if "--specials" in sys.argv:
    # Select starts an isolated cycle of controlled encounters for recording.
    s=s[:a]+"""static void step(void *ctx){
 int id=VENOSHOCK+(seq/20)%12,t=seq%20;
 if(!t){
  begin_run((id-4)%4,(Plan){QUICK,0,0,0},0);
  g.used=0;g.x=-32;g.y=10;
  g.special.selected=id;g.rank[BOON_BASE+id]=1;
  for(int i=1;i<=5;i++){
   g.m[i]=(Mob){-14+i*17,10+(i>2?(i%2?1:-1)*16:0),50};
   g.max_enemy[i]=50;g.kind[i]=i%2?3:5;
   if(id==KNOCK_OFF && i<4)g.m[i].hp=10;
  }
  if(id==SCALE_SHOT || id==AVALANCHE){
   g.x=0;
   for(int i=1;i<=5;i++)g.m[i]=(Mob){ring[i*4]*3/4,10-ring[(i*4+8)&31]*3/4,50};
  }
 }
 g.ticks=90+t;
 if(g.guard)g.guard--;
 if(g.shot)g.shot--;
 combat();
 if(t==2){
  fire_special(id);
  if(id==METAL_BURST)for(int i=0;i<22;i++)special_tick();
 }else if(t>2)special_tick();
 for(int i=1;i<=5;i++)if(g.m[i].hp)special_holds(i);
 seq++;
 layer_mark_dirty(layer);
 timer=app_timer_register(100,step,NULL);
}
"""+s[b:]
    s=s.replace("static int page;","static int page,seq;")
    s=s.replace(" ButtonId b=click_recognizer_get_button_id(ref);"," if(!seq){light_enable(true);step(NULL);return;}\n ButtonId b=click_recognizer_get_button_id(ref);")
    s=s.replace("label(c,buf,-cy,SMALL,GColorWhite);","label(c,special_names[g.special.selected],-cy,SMALL,GColorWhite);")
    s=s.replace("g.special.miss || (g.special.ttl && special_life[g.special.selected]-g.special.ttl<7)","false")
    f.write_text(s)
    sys.exit()
s=s[:a]+"""static int seq;
static void step(void *ctx){
 int id=(seq/16)%HEALTH,phase=seq%16;
 if(!phase){
  start(id<4?id:id==ROCK?0:id==BUBBLE?2:3);
  g.ticks=100;
  g.used=0;
  g.rank[id]=1;
  g.x=-16;g.y=4;
  g.m[1]=(Mob){id==VINE?26:id==AURA?12:id==BUBBLE?28:50,4,90};
  g.kind[1]=3;
 }
 g.ticks++;if(g.shot)g.shot--;
 combat();
 if(phase==3)cast(id);
 seq++;
 layer_mark_dirty(layer);
 timer=app_timer_register(120,step,NULL);
}
"""+s[b:]
s=s.replace(" window_stack_push(win,true);"," window_stack_push(win,true);light_enable(true);step(NULL);")
s=s.replace("label(c,buf,-cy,SMALL,GColorWhite);","label(c,cards[g.cast_move==0 && g.ticks<104?((seq-1)/16)%HEALTH:g.cast_move],-cy,SMALL,GColorWhite);")
s=s.replace("static int seq;","").replace("static int page;","static int page,seq;")
f.write_text(s)
