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

M2C_UNK update_camera_effect(M2C_UNK);                     /* extern */

/**
 * Slot-0 wrapper: updates/spawns the camera effect for slot 0 by calling update_camera_effect(0),
 * which works out the spawn point and velocity from the camera-motion anchor, aim state and view
 * direction, sweep-snaps the point to level geometry, and starts the effect channel.
 */
void update_camera_effect_0(void) {
    update_camera_effect(0);
}

