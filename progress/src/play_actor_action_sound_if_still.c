/* machine draft (m2c) for gcc-2.7.2-kmc -G0 -mips3 -mgp32 -mfp32 -O2, tried by autopilot */
#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

s32 play_sound();
extern s32 gBody;
extern void *gActor;

/**
 * Plays the sound attached to the given actor action index once, when the actor's speed is zero, and
 * latches flag 0x400 in gActor+0x48 so it does not repeat. Callers in the actor AI pass action indexes
 * 0xF, 0x11, or 0x12 with the actor's speed field from +0x6C.
 */
void play_actor_action_sound_if_still(s32 actionIndex, f32 speed) {
    s16 soundId;
    s32 flags48;
    void *actionEntry;
    void *soundEntry;

    if (!(M2C_FIELD(gActor, s32 *, 0x44) & 0x10000000) && (speed == 0.0f)) {
        flags48 = M2C_FIELD(gActor, s32 *, 0x48);
        if (!(flags48 & 0x400)) {
            M2C_FIELD(gActor, s32 *, 0x48) = (s32) (flags48 | 0x400);
            actionEntry = *(s32 *)(((actionIndex & 0xFFFF) * 0x38) + M2C_FIELD(M2C_FIELD(gActor, void **, 0x10C), s32 *, 0x30));
            if (actionEntry != NULL) {
                soundEntry = M2C_FIELD(actionEntry, void **, 4);
                if (soundEntry != NULL) {
                    soundId = M2C_FIELD(soundEntry, s16 *, 2);
                    if (soundId != -1) {
                        play_sound(soundId, gBody + 0x24, 0);
                    }
                }
            }
        }
    }
}

