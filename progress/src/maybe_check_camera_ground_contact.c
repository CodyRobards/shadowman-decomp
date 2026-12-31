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

M2C_UNK check_camera_ground_contact();                            /* extern */
extern s16 gCameraMotionCounter;

/**
 * Once the camera-motion counter (gCameraMotionCounter, the s16 at gCameraMotion+0x2E) reaches 0x15,
 * delegates to check_camera_ground_contact, which settles the camera on the ground and switches its
 * motion accordingly. Called through a table (no direct callers found); a sibling wrapper at
 * 0x802C7088 does the same with threshold 0xB for update_camera_action_motion.
 */
void maybe_check_camera_ground_contact(void) {
    if (gCameraMotionCounter >= 0x15) {
        check_camera_ground_contact();
    }
}

