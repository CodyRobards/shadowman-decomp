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

M2C_UNK play_sound(s16, void *, M2C_UNK);        /* extern */

/**
 * Plays the effect owner's sound for the given slot (callers pass 0, 2 or 3, e.g. 2 for a
 * camera-object contact). It locates the owner's class state record
 * (owner->type->states[owner->state], 0x50-byte records) and, unless the slot word at
 * record+0x34+soundSlot*4 is -1, plays the sound id stored in its high halfword (+0x36) at the owner's
 * position (owner+0x54).
 */
void play_effect_sound(void *effectOwner, s32 soundSlot) {
    void *stateRecord;

    stateRecord = (void *)(uintptr_t)((M2C_FIELD(effectOwner, s32 *, 0x44) * 0x50) + M2C_FIELD(M2C_FIELD(effectOwner, void **, 8), s32 *, 8) + (soundSlot * 4));
    if (M2C_FIELD(stateRecord, s32 *, 0x34) != -1) {
        play_sound(M2C_FIELD(stateRecord, s16 *, 0x36), effectOwner + 0x54, 0);
    }
}
