/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */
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

M2C_UNK gather_sphere_contacts(M2C_UNK *, s32);              /* extern */
extern s32 gCameraSweep;
extern M2C_UNK gCameraPos;

/**
 * Starts a sphere contact query centred on the camera position (gCameraPos) with the camera sweep
 * radius (gCameraSweep), by forwarding both to gather_sphere_contacts. try_move_camera calls it before
 * sweeping the camera with collision response.
 */
void gather_camera_contacts(void) {
    gather_sphere_contacts(&gCameraPos, gCameraSweep);
}

