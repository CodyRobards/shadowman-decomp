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

M2C_UNK start_motion(M2C_UNK *, M2C_UNK *, M2C_UNK, M2C_UNK, s32, s32); /* extern */
extern M2C_UNK gCameraMotion;
extern M2C_UNK gCamera;

/**
 * Starts the camera surface motion on the camera object: calls start_motion with object &gCamera,
 * motion state &gCameraMotion, motion id 0x2C, start frame 0xA, parameter 0x4B, in motion slot 2.
 * Called by update_camera_motion_and_particles and update_camera_with_surface_motion.
 */
void start_camera_surface_motion(void) {
    start_motion(&gCamera, &gCameraMotion, 0x2C, 0xA, 0x4B, 2);
}

