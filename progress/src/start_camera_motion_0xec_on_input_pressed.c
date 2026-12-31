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
extern s32 gInputPressed;
extern M2C_UNK gCameraMotion;
extern M2C_UNK gCamera;

/**
 * While bit 0x100 of gInputPressed is set, stores the ROM float at 0x218830 into the field at +0x14C
 * of the object pointed to by gCameraMotion+0x44, then starts camera motion 0xEC on
 * gCamera/gCameraMotion (frame 0xA, arg 0x32, slot 0).
 */
void start_camera_motion_0xec_on_input_pressed(void) {
    M2C_UNK *cameraMotionData;
    if (gInputPressed & 0x100) {
        cameraMotionData = &gCameraMotion;
        M2C_FIELD(M2C_FIELD(cameraMotionData, void **, 0x44), f32 *, 0x14C) = (f32) *(f32 *)0x218830;
        start_motion(&gCamera, cameraMotionData, 0xEC, 0xA, 0x32, 0);
    }
}

