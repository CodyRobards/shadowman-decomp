f32 random_offset(f32); f32 random_scaled(f32); s32 spawn_effect(s32, f32*, s32*, f32, f32, s32); s32 run_contact_callback(void*,s32); s32 play_effect_sound(void*,s32); extern s32 D_80036DE4; extern f32 gSweepState[];

/**
 * Table-dispatched contact/event handler (no direct callers). Event 2
 * forwards to run_contact_callback with the contact argument, then clears
 * the word at object+0x30 and returns. Any event other than 0 or 2 returns
 * immediately (the +0x30 word is left alone). Event 0 spawns effect 0x34
 * at gSweepState's position (+0x80) jittered per axis by random_offset of
 * the ROM constant at 0x21698C, with random-scaled size parameters from
 * the ROM constants at 0x216990-0x21699C, plays effect sound 2, and clears
 * the word at object+0x30. The absolute ROM float addresses are kept
 * verbatim for the match; that segment is not loaded/readable here.
 */
void handle_actor_contact_event(void *object, s32 eventType, s32 contactArg) {
 f32 effectPos[3]; f32 jitterScale; f32 effectScale;
 if (eventType == 2) { run_contact_callback(object,contactArg); *(s32*)((u8*)object+0x30)=0; return; }
 if (eventType != 0) return;
 jitterScale=*(f32*)0x21698C;
 effectPos[0]=gSweepState[0x80/4]+random_offset(jitterScale);
 effectPos[1]=gSweepState[0x84/4]+random_offset(jitterScale);
 effectPos[2]=gSweepState[0x88/4]+random_offset(jitterScale);
 effectScale=random_scaled(*(f32*)0x216990)+*(f32*)0x216994;
 spawn_effect(0x34,effectPos,&D_80036DE4,effectScale,random_scaled(*(f32*)0x216998)+*(f32*)0x21699C,3);
 play_effect_sound(object,2);
 *(s32*)((u8*)object+0x30)=0;
}
