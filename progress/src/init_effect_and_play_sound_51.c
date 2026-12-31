/* adapted from similar verified C in func_8005C4B8 in TWINE (matched), with its names changed by decompdecomp */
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

void init_effect_lifetime(void *);                            /* extern */
void play_sound_by_index(void *, s32);                /* extern */

/**
 * Effect spawn callback (no direct callers; reached through a pointer):
 * initialises the effect's lifetime fields, then plays indexed sound 51
 * (0x33) at the effect's position. The effect pointer arrives in $a0 and
 * is preserved in $s0 across both calls.
 */
void init_effect_and_play_sound_51(void *effect) {
    init_effect_lifetime(effect);
    play_sound_by_index(effect, 51);
}
