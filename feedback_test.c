#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include "src/c/game.h"

// Capture calls without requiring a physical speaker or vibration motor.
typedef struct { const uint32_t *durations; int num_segments; } VibePattern;
static int singles,doubles,sounds,last_volume,last_count,trace;
static void vibes_enqueue_custom_pattern(VibePattern p){
 if(p.num_segments==1){assert(p.durations[0]==55);singles++;}
 else{
  assert(p.num_segments==3 && p.durations[0]==95 && p.durations[1]==100 && p.durations[2]==95);
  doubles++;
 }
}
static void vibes_cancel(void){}
#ifdef PBL_PLATFORM_EMERY
enum {SpeakerWaveformSquare,SpeakerWaveformTriangle};
typedef struct { int note,wave,ms,volume,reserved; } SpeakerNote;
static void speaker_stop(void){}
static void speaker_play_notes(const SpeakerNote *notes,int n,int volume){
 assert(n>=2 && n<=6 && volume>0 && volume<=100);
 if(trace)printf("%d",volume);
 for(int j=0;j<n;j++){
  assert(notes[j].note>=36 && notes[j].note<=96 && notes[j].ms>=10 && notes[j].ms<=200);
  if(trace)printf(" %d,%d,%d",notes[j].note,notes[j].wave,notes[j].ms);
 }
 if(trace)puts("");
 last_count=n;last_volume=volume;sounds++;
}
#endif
#include "src/c/feedback.h"
static void frame(void){
 int before=g.hp;
 tick(0);
 hit_feedback(g.hp<before,g.landed);
}
int main(int argc,char **argv){
#ifdef PBL_PLATFORM_EMERY
 if(argc>1){
  trace=1;start(0);hit_feedback(false,true);hit_feedback(true,true);
  g.warning=world.windup=17;hit_feedback(false,false);g.warning=0;
  g.mode=BOOST;hit_feedback(false,false);g.mode=RUN;
  for(int id=0;id<6;id++)special_feedback(id,false);
  g.mode=WON;hit_feedback(false,true);g.mode=LOST;hit_feedback(true,false);
  return 0;
 }
#endif
 start(0);
 g.m[1]=(Mob){0,5,5};
 frame();frame();
 assert(doubles==1 && singles==0 && g.hp==9);
 frame();assert(!g.landed && doubles==1 && singles==0);
 hit_feedback(false,true);
 assert(singles==1);
#ifdef PBL_PLATFORM_EMERY
 assert(sounds==2 && last_count==2 && last_volume==24);
#else
 assert(!sounds);
#endif
 int before=sounds;
 volume=0;
 hit_feedback(true,true);
 hit_feedback(false,true);
 hit_feedback(false,true);
 hit_feedback(false,true);
 assert(sounds==before && doubles==2 && singles==2);
 vibration=false;
 volume=100;
 hit_feedback(true,false);
#ifdef PBL_PLATFORM_EMERY
 assert(last_volume==100 && last_count==3);
#endif
 before=sounds;
 hit_feedback(false,true);
 assert(doubles==2 && singles==2 && sounds==before);
#ifdef PBL_PLATFORM_EMERY
 hit_feedback(false,true);
 assert(last_volume==47 && last_count==2);
 g.warning=world.windup=17;
 hit_feedback(false,true);assert(last_volume==65 && last_count==2);
 g.warning=0;
 for(int id=0;id<SPECIAL_COUNT;id++){
  special_feedback(id,true);before=sounds;
  assert(last_volume==65 && last_count==3);
  hit_feedback(false,true);assert(sounds==before);
  volume=0;special_feedback(id,true);assert(sounds==before);volume=100;
 }
 g.mode=BOOST;hit_feedback(false,false);assert(last_count==6);
 g.mode=WON;hit_feedback(false,true);assert(last_count==6);
 g.mode=LOST;hit_feedback(true,false);assert(last_count==4);
#endif
 volume=0;
 before=sounds;
 hit_feedback(true,true);
 assert(doubles==2 && singles==2 && sounds==before);
 stop_feedback();
 assert(!audio_wait && !haptic_wait);
 puts("Audio, volume, pulse spacing, damage priority and mute passed");
}
