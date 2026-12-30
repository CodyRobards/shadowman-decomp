extern void stop_sound(s32);
extern void set_slot_actor(s32, s32);
extern void call_effect_channel_handler(s32, s32);
extern void init_effect_channel(s32, s32);
extern void play_indexed_sound(void *, s32);
extern void request_actor_scene(s32, s32, s32);
extern s32 gActorSlots[];
extern s32 gEmitterSounds;
extern s32 gCameraEffectSounds;
extern char gCameraPos[];
extern s16 gSlotActorSaveRecord[];

/**
 * Unloads actor slot 0 (called by clear_slot_actors and by update_actor_slot_input with restoreValue 0
 * when a button is pressed): stops the camera-effect and emitter sounds (playing indexed sound 0x23 at
 * the camera after stopping the camera sound), reinitialises effect channel 0, and unless slot 1 holds
 * actor 7 (gActorSlots[5]) calls effect channel handler (4, -0x2710). If slot 0 is occupied it first
 * saves restoreValue and the high half of slot 0's id word into gSlotActorSaveRecord, then clears slot
 * 0 with set_slot_actor(-1, 0) and requests scene (-1, 0, 0x50) for it.
 */
void unload_first_slot_actor(s16 restoreValue) {
    if (gCameraEffectSounds != 0) {
        stop_sound(gCameraEffectSounds);
        gCameraEffectSounds = 0;
        play_indexed_sound(gCameraPos, 0x23);
    }
    if (gEmitterSounds != 0) {
        stop_sound(gEmitterSounds);
        gEmitterSounds = 0;
    }
    init_effect_channel(0, 0);
    if (gActorSlots[5] != 7) {
        call_effect_channel_handler(4, -0x2710);
    }
    if (gActorSlots[1] != -1) {
        gSlotActorSaveRecord[0] = restoreValue;
        gSlotActorSaveRecord[4] = ((u16 *)gActorSlots)[3];
    }
    set_slot_actor(-1, 0);
    request_actor_scene(-1, 0, 0x50);
}

