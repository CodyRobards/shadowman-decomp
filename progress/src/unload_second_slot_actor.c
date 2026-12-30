extern void stop_sound(s32);
extern void set_slot_actor(s32, s32);
extern void call_effect_channel_handler(s32, s32);
extern void init_effect_channel(s32, s32);
extern void play_indexed_sound(void *, s32);
extern void request_actor_scene(s32, s32, s32);
typedef struct { s32 first; s32 second; } P2;
extern P2 gCameraEffectSounds;
extern P2 gEmitterSounds;
typedef struct { s32 unk00; s32 first; s32 firstBusy; s32 unk0C; s32 unk10; s32 second; u16 secondBusyLo; u16 secondBusyHi; } P3;
extern P3 gActorSlots;
typedef struct { s16 slot0Flag; s16 slot1Flag; s16 unk04; s16 unk06; s16 slot0SavedId; s16 slot1SavedId; } P4;
extern P4 gSlotActorSaveRecord;
extern char gCameraPos;

/**
 * Unloads slot 1's actor: stops the second camera-effect and emitter sounds,
 * re-initialises effect channel 1, and (unless slot 0 holds actor 7) notifies
 * the effect channel handler. If slot 1 is occupied (second != -1), its saved
 * id halfword (the upper half of the slot-1 word) and the caller flag are
 * stored in gSlotActorSaveRecord for a later restore. Finally slot 1 is
 * cleared (set_slot_actor(-1, 1)) and its scene request is withdrawn.
 * Mirror of unload_first_slot_actor for slot 0.
 */
void unload_second_slot_actor(s16 saveFlag) {
    if (gCameraEffectSounds.second != 0) {
        stop_sound(gCameraEffectSounds.second);
        gCameraEffectSounds.second = 0;
        play_indexed_sound(&gCameraPos, 0x23);
    }
    if (gEmitterSounds.second != 0) {
        stop_sound(gEmitterSounds.second);
        gEmitterSounds.second = 0;
    }
    init_effect_channel(1, 0);
    if (gActorSlots.first != 7) {
        call_effect_channel_handler(4, -0x2710);
    }
    if (gActorSlots.second != -1) {
        gSlotActorSaveRecord.slot1Flag = saveFlag;
        gSlotActorSaveRecord.slot1SavedId = *(u16 *)((char *)&gActorSlots + 0x16);
    }
    set_slot_actor(-1, 1);
    request_actor_scene(-1, 1, 0x50);
}
