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

M2C_UNK fire_weapon_shot(M2C_UNK);                     /* extern */

/**
 * Fires the weapon shot for channel/weapon index 1 by calling fire_weapon_shot(1), the channel-1
 * counterpart of fire_effect_channel_0. Reached through a pointer/table rather than a direct call.
 */
void fire_weapon_shot_channel_1(void) {
    fire_weapon_shot(1);
}

