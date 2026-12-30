extern void stop_sound(s32);
extern void set_slot_actor(s32, s32);
extern void call_effect_channel_handler(s32, s32);
extern void init_effect_channel(s32, s32);
extern void play_indexed_sound(void *, s32);
extern void request_actor_scene(s32, s32, s32);
typedef struct { s32 a; s32 b; } P2;
extern P2 gCameraEffectSounds;
extern P2 gEmitterSounds;
typedef struct { s32 a; s32 b; s32 c; s32 d; s32 e; s32 f; u16 g; u16 h; } P3;
extern P3 gActorSlots;
typedef struct { s16 a; s16 b; s16 c; s16 d; s16 e; s16 f; } P4;
extern P4 gSlotActorSaveRecord;
extern char gCameraPos;

void unload_second_slot_actor(s16 arg0) {
    if (gCameraEffectSounds.b != 0) {
        stop_sound(gCameraEffectSounds.b);
        gCameraEffectSounds.b = 0;
        play_indexed_sound(&gCameraPos, 0x23);
    }
    if (gEmitterSounds.b != 0) {
        stop_sound(gEmitterSounds.b);
        gEmitterSounds.b = 0;
    }
    init_effect_channel(1, 0);
    if (gActorSlots.b != 7) {
        call_effect_channel_handler(4, -0x2710);
    }
    if (gActorSlots.f != -1) {
        gSlotActorSaveRecord.b = arg0;
        gSlotActorSaveRecord.f = *(u16 *)((char *)&gActorSlots + 0x16);
    }
    set_slot_actor(-1, 1);
    request_actor_scene(-1, 1, 0x50);
}

