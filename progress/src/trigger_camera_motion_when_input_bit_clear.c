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

M2C_UNK stop_sound(s32);                         /* extern */
M2C_UNK start_motion(M2C_UNK *, M2C_UNK *, M2C_UNK, M2C_UNK, s32, s32); /* extern */
M2C_UNK init_effect_channel(M2C_UNK, M2C_UNK);            /* extern */
M2C_UNK play_indexed_sound(M2C_UNK *, M2C_UNK);          /* extern */
extern s32 gInputHeld;
extern s32 gCameraEffectSounds;
extern M2C_UNK gCameraMotion;
extern M2C_UNK gCamera;
extern M2C_UNK gCameraPos;
extern u8 D_8007DBC0;

/**
 * Camera-motion callback reached through a table. While input bit 0x100 is clear in gInputHeld: if the
 * flag byte D_8007DBC0 is nonzero it stops the current camera effect sound (clearing
 * gCameraEffectSounds) and plays indexed sound 0x23 at the camera position; then it resets effect
 * channel 0 and starts motion 0xEA on the camera (frame 0xA, slot 0).
 */
void trigger_camera_motion_when_input_bit_clear(void) {
    s32 *cameraEffectSoundPtr;
    if (!(gInputHeld & 0x100)) {
        if (D_8007DBC0 != 0) {
            cameraEffectSoundPtr = &gCameraEffectSounds;
            if ((*cameraEffectSoundPtr) != 0) {
                stop_sound((*cameraEffectSoundPtr));
                (*cameraEffectSoundPtr) = 0;
            }
            play_indexed_sound(&gCameraPos, 0x23);
        }
        init_effect_channel(0, 0);
        start_motion(&gCamera, &gCameraMotion, 0xEA, 0xA, 0x46, 0);
    }
}

