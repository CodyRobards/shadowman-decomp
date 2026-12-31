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

M2C_UNK init_effect_channel(M2C_UNK, M2C_UNK);            /* extern */

/**
 * Initialises effect channel 0 with starting effect index 0 by calling init_effect_channel(0, 0),
 * which loads that channel's parameters from its selected effect definition when a channel is pending.
 * Called indirectly through a table (no direct callers); sibling wrappers initialise the other
 * channels the same way.
 */
void init_effect_channel_0(void) {
    init_effect_channel(0, 0);
}

