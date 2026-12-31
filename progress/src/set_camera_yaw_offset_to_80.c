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

/**
 * Sets gCameraYawOffsetSetting to 80 (0x50), like the neighbouring set_camera_yaw_offset_to_160/150
 * helpers; apply_camera_yaw_offset_setting later adds this offset to the camera yaw. Called through a
 * table (no direct callers).
 */
void set_camera_yaw_offset_to_80(void) {
    gCameraYawOffsetSetting = 0x50;
}

