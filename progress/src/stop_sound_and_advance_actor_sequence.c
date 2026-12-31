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

M2C_UNK stop_sound(s32);                         /* extern */
M2C_UNK advance_actor_sequence(void *);                      /* extern */
s32 flag_is_set(M2C_UNK);                         /* extern */

/**
 * Behaviour step called through a table: while flag 0xA7 is set, it stops the sound at
 * behaviourState+4 (entry->actor at +8, state at actor+0x6C) if one is playing, clears the handle, and
 * advances the actor's sequence step.
 */
void stop_sound_and_advance_actor_sequence(void *entry) {
    s32 soundHandle;
    void *behaviourState;

    if (flag_is_set(0xA7) != 0) {
        behaviourState = M2C_FIELD(M2C_FIELD(entry, void **, 8), void **, 0x6C);
        soundHandle = M2C_FIELD(behaviourState, s32 *, 4);
        if (soundHandle != 0) {
            stop_sound(soundHandle);
            M2C_FIELD(behaviourState, s32 *, 4) = 0;
        }
        advance_actor_sequence(entry);
    }
}

