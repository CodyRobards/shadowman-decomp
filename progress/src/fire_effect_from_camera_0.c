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

M2C_UNK fire_effect_from_camera(M2C_UNK);                     /* extern */

/**
 * Channel-0 wrapper: fires the camera effect projectile for channel 0 by calling
 * fire_effect_from_camera(0), which transforms the channel's muzzle offset through the camera motion,
 * picks a velocity toward the aim target / along the aim direction / straight ahead, sweep-snaps the
 * spawn point, and starts the effect channel.
 */
void fire_effect_from_camera_0(void) {
    fire_effect_from_camera(0);
}

