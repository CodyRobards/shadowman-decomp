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

M2C_UNK spawn_camera_motion_aim_effect(M2C_UNK);                     /* extern */

/**
 * Slot-0 wrapper: spawns the camera-motion aim effect for slot 0 by calling
 * spawn_camera_motion_aim_effect(0), which transforms the slot's anchor by its camera-motion node,
 * rotates a forward vector by the camera matrix, and spawns the effect there (playing sound 0x48 if
 * the spawn fails).
 */
void spawn_camera_motion_aim_effect_0(void) {
    spawn_camera_motion_aim_effect(0);
}

