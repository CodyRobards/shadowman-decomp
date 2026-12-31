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

M2C_UNK spawn_aimed_effect_for_channel(M2C_UNK);                     /* extern */

/**
 * Spawns the aimed effect for the right channel (channel 1), delegating to
 * spawn_aimed_effect_for_channel; the channel-0 counterpart is the wrapper at 0x80265B30.
 */
void spawn_right_aimed_effect_for_channel(void) {
    spawn_aimed_effect_for_channel(1);
}

