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

M2C_UNK spawn_camera_aim_effect(M2C_UNK);                     /* extern */

/**
 * Slot-1 wrapper: spawns the camera-aim effect for slot 1 by calling spawn_camera_aim_effect(1). Its
 * sibling spawn_camera_aim_effect_0 does the same for slot 0.
 */
void spawn_camera_aim_effect_1(void) {
    spawn_camera_aim_effect(1);
}

