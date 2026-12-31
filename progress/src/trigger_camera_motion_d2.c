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
s32 get_state_value(M2C_UNK);                         /* extern */
M2C_UNK update_effect_channel_charge(M2C_UNK);                     /* extern */
extern s32 gInputHeld;
extern M2C_UNK gCameraMotion;
extern M2C_UNK gCamera;

/**
 * If input-held bit 0x200 is clear or state value 3 is zero, stores the ROM float at 0x21882C into the
 * float at camera-motion data +0x20C and starts camera motion 0xD2 (frame 0xA, slot 1) on the camera.
 * Always charges effect channel 1 afterwards.
 */
void trigger_camera_motion_d2(void) {
    M2C_UNK *cameraMotion;
    if (!(gInputHeld & 0x200) || (get_state_value(3) == 0)) {
        cameraMotion = &gCameraMotion;
        M2C_FIELD(M2C_FIELD(cameraMotion, void **, 0x44), f32 *, 0x20C) = (f32) *(f32 *)0x21882C;
        start_motion(&gCamera, cameraMotion, 0xD2, 0xA, 0, 1);
    }
    update_effect_channel_charge(1);
}

