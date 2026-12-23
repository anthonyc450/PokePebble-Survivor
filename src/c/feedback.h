#pragma once
static int volume=50;
static bool vibration=true;
static uint8_t haptic_wait,audio_wait;

static void haptic_hit(bool hurt,bool landed){
 if(vibration && hurt){
  static const uint32_t damage_pattern[]={95,100,95};
  vibes_cancel();
  vibes_enqueue_custom_pattern((VibePattern){.durations=damage_pattern,.num_segments=3});
  haptic_wait=3;
 }else if(vibration && landed && !haptic_wait){
  static const uint32_t impact[]={55};
  vibes_enqueue_custom_pattern((VibePattern){.durations=impact,.num_segments=1});
 }
}
#ifdef PBL_PLATFORM_EMERY
// The original game's two pitch sweeps are voiced higher on the small speaker.
#define TRI(m,ms) {m,SpeakerWaveformTriangle,ms,0,0}
static const SpeakerNote impact_notes[]={TRI(82,19),TRI(66,26)};
static const SpeakerNote hurt_notes[]={TRI(74,48),TRI(67,46),TRI(62,48)};
static const SpeakerNote warn_notes[]={TRI(76,45),TRI(83,75)};
// Keep the two-note warning rhythm, varying pitch with the attack effect.
static const SpeakerNote legend_notes[][2]={
 [L_SLAM]={TRI(62,45),TRI(69,75)},[L_STAR]={TRI(81,45),TRI(93,75)},
 [L_FIRE]={TRI(74,45),TRI(82,75)},[L_WATER]={TRI(69,45),TRI(76,75)},
 [L_LEAF]={TRI(72,45),TRI(77,75)},[L_DARK]={TRI(65,45),TRI(71,75)},
 [L_ZAP]={TRI(80,45),TRI(89,75)}
};
static const SpeakerNote level_notes[]={TRI(72,70),TRI(76,70),TRI(79,70),TRI(84,70),TRI(88,70),TRI(91,100)};
static const SpeakerNote win_notes[]={TRI(72,65),TRI(76,65),TRI(79,65),TRI(84,65),TRI(88,65),TRI(91,170)};
static const SpeakerNote loss_notes[]={TRI(72,130),TRI(69,130),TRI(65,130),TRI(60,180)};
static const SpeakerNote special_notes[][3]={
 {TRI(60,46),TRI(67,48),TRI(76,75)}, // rising
 {TRI(83,40),TRI(79,50),TRI(88,68)}, // flutter
 {TRI(72,52),TRI(79,52),TRI(84,80)}, // flowing
 {TRI(78,30),TRI(90,35),TRI(83,70)}, // electric
 {TRI(75,48),TRI(71,50),TRI(66,70)}, // shadow
 {TRI(64,45),TRI(57,50),TRI(69,74)}  // impact
};
static void play_cue(const SpeakerNote *notes,int n,int amount,int frames){
 if(!volume)return;
 speaker_stop();
 speaker_play_notes(notes,n,(volume*amount+99)/100);
 audio_wait=frames;
}
static void special_feedback(int id,bool landed){
 static const uint8_t voice[SPECIAL_COUNT]={0,1,2,3,4,5,2,4,1,3,4,1,5,5,1,0};
 haptic_hit(false,landed);
 if(g.mode==WON)play_cue(win_notes,6,70,5);
 else play_cue(special_notes[voice[id]],3,65,2);
}
#undef TRI
#endif
// Reserve enough time for the double pulse and each cue before the next hit.
static void hit_feedback(bool hurt, bool landed){
 if(haptic_wait)haptic_wait--;
 if(audio_wait)audio_wait--;
 haptic_hit(hurt,landed);
#ifdef PBL_PLATFORM_EMERY
 if(g.mode==WON)play_cue(win_notes,6,70,5);
 else if(g.mode==LOST)play_cue(loss_notes,4,68,6);
 else if(hurt)play_cue(hurt_notes,3,100,2);
 else if(g.mode==BOOST)play_cue(level_notes,6,65,5);
 else if(g.warning && g.warning==world.windup){
  const SpeakerNote *notes=world.cast.count?legend_notes[signatures[world.cast.id].fx]:warn_notes;
  play_cue(notes,2,65,2);
 }
 else if(landed && !audio_wait)play_cue(impact_notes,2,47,1);
#endif
}
static void stop_feedback(void){
 haptic_wait=audio_wait=0;
 vibes_cancel();
#ifdef PBL_PLATFORM_EMERY
 speaker_stop();
#endif
}
