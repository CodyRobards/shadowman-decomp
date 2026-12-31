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

s32 sound_effect_suppression_active();                                /* extern */
M2C_UNK func_80109DB4(M2C_UNK);                     /* extern */
M2C_UNK setMem(M2C_UNK *, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK start_motion(M2C_UNK *, M2C_UNK *, M2C_UNK, M2C_UNK, s32, s32); /* extern */
s32 get_state_value(M2C_UNK);                         /* extern */
M2C_UNK spawn_camera_motion_particle(M2C_UNK *, M2C_UNK *, M2C_UNK); /* extern */
extern s32 gInputHeld;
extern u8 gPendingShotEffectFlag;
extern M2C_UNK gCameraMotionPoint13Offset;
extern s32 gAltViewActive;
extern M2C_UNK gCameraMotion;
extern s16 D_8007552C;
extern M2C_UNK gCamera;
extern u8 gEffectForceActiveFlag;

/**
 * Shot camera-motion trigger (variant starting motion 0xF9 in slot 1): runs when fire button bit 0x200
 * is not held, or when state 9 is inactive, the camera-motion counter at +0x14 has reached 0x29 and
 * the effect force-active flag is clear. It zeroes a local offset, and if not in alt view and a shot
 * effect is pending, clears the pending flag and spawns the type-13 track particle at that zero
 * offset; then starts camera motion 0xF9 and, when state 9 is inactive and no music/sway condition
 * holds, calls func_80109DB4(1).
 */
void trigger_shot_camera_motion_249(void) {
    char zeroOffset[0x10];

    if (!(gInputHeld & 0x200) || ((get_state_value(9) == 0) && (D_8007552C >= 0x29) && (gEffectForceActiveFlag == 0))) {
        setMem(zeroOffset, 0, 0xC);
        if ((gAltViewActive == 0) && (gPendingShotEffectFlag != 0)) {
            gPendingShotEffectFlag = 0;
            spawn_camera_motion_particle(zeroOffset, &gCameraMotionPoint13Offset, 0xD);
        }
        start_motion(&gCamera, &gCameraMotion, 0xF9, 0xA, 0x46, 1);
        if ((get_state_value(9) == 0) && (sound_effect_suppression_active() == 0)) {
            func_80109DB4(1);
        }
    }
}

