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

extern M2C_UNK gCamera;

/**
 * Tilts the camera by a fixed step: adds the ROM float constant at
 * 0x217F30 to the camera pitch at gCamera+0x18 (0x80075580, gCameraPitch).
 * Called through a table (no direct callers found).
 */
void add_constant_to_camera_pitch(void) {
    M2C_UNK *cameraBase;
    cameraBase = &gCamera;
    M2C_FIELD(cameraBase, f32 *, 0x18) = (f32) (M2C_FIELD(cameraBase, f32 *, 0x18) + *(f32 *)0x217F30);
}
