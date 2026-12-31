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

extern s16 gCameraYawOffsetSetting;
extern f32 gCameraYaw;
extern f32 gApproachYaw;

/**
 * Recomputes the camera yaw from the approach yaw: subtracts the yaw-offset setting remapped as (500 -
 * setting) * 180 / 500 (integer division) from gApproachYaw and stores the result in gCameraYaw.
 */
void apply_camera_yaw_offset_setting(void) {
    gCameraYaw = gApproachYaw - (f32) (((0x1F4 - gCameraYawOffsetSetting) * 0xB4) / 500);
}

