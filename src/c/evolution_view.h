#pragma once
// Names and forms use the same order as world_art.py.
static const char form_names[EVOLVED_FORMS][12]={
 "Charmeleon","Charizard","Ivysaur","Venusaur","Wartortle","Blastoise","Raichu",
 "Bayleef","Meganium","Quilava","Typhlosion","Croconaw","Feraligatr",
 "Grovyle","Sceptile","Combusken","Blaziken","Marshtomp","Swampert",
 "Grotle","Torterra","Monferno","Infernape","Prinplup","Empoleon",
 "Servine","Serperior","Pignite","Emboar","Dewott","Samurott",
 "Quilladin","Chesnaught","Braixen","Delphox","Frogadier","Greninja",
 "Dartrix","Decidueye","Torracat","Incineroar","Brionne","Primarina",
 "Thwackey","Rillaboom","Raboot","Cinderace","Drizzile","Inteleon"
};
static int evolution_frame;
static const char *form_name(int actor){
#ifdef PBL_PLATFORM_EMERY
 if(world.mode==MEGA && alternate_mega)return mega_names[g.hero];
#endif
 return actor<EVOLVED_START?names[g.partner]:form_names[actor-EVOLVED_START];
}
static void evolution_view(GContext *c){
 int f=evolution_frame-1;
 int next=partner_actor(),old=form_actor(g.partner,growth(g.level-1));
#ifdef PBL_PLATFORM_EMERY
 if(world.mode==MEGA && alternate_mega)old=next;
#endif
 bool reveal=f>=SWAP_FRAME;
 int actor=reveal?next:old;
 // PokéTide's lift, swap at 2.1 s and descent. Draw the partner between
 // the two halves of each effect, anchored just above its feet.
 int lift=f<14?f*24/14:f<27?24:(33-f)*4;
 int y=13-lift;
 label(c,old==next?"Power up!":reveal?"Evolved!":"Evolving...",-78,BIG,MINT);
 draw_packed(c,load_record(RESOURCE_ID_EVO_FX,2*f),0,y-4,2,false);
 draw_packed(c,load_pose(actor,(f/3)%2,0),0,y,2,false);
 draw_packed(c,load_record(RESOURCE_ID_EVO_FX,2*f+1),0,y-4,2,false);
 label(c,form_name(actor),34,MID,GColorWhite);
 char buf[28];
 snprintf(buf,sizeof buf,"Lv %d   +1 HP   +1 ATK",g.level);
 label(c,buf,57,SMALL,GOLD);
}
static void animate_evolution(void *ctx){
 timer=NULL;
 if(g.mode!=BOOST || ++evolution_frame>EVOLUTION_FRAMES)evolution_frame=0;
 else timer=app_timer_register(100,animate_evolution,NULL);
 layer_mark_dirty(layer);
}
