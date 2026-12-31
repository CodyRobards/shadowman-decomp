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

void spawn_camera_motion_aim_effect(s32 slot);                     /* extern */

/**
 * Spawns the slot-1 camera-motion aim effect. Thin wrapper over
 * spawn_camera_motion_aim_effect(1), called through a table/pointer (no
 * direct callers); its sister at 802666E4 does the same for slot 0.
 */
void spawn_camera_motion_aim_effect_slot1(void) {
    spawn_camera_motion_aim_effect(1);
}
