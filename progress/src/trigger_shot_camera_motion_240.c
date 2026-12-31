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
extern u8 D_80030E58;
extern M2C_UNK gChannel0EffectOffset;
extern s32 gAltViewActive;
extern M2C_UNK gCameraMotion;
extern s16 gCameraMotionSlot0Counter;
extern M2C_UNK gCamera;
extern u8 gEffectForceActiveFlag;

/**
 * Shot camera-motion trigger (variant starting motion 0xF0 in slot 0): runs when fire button bit 0x100
 * is not held, or when state 9 is inactive, the slot-0 camera-motion counter at gCameraMotion+0x12 has
 * reached 0x29 and the effect force-active flag gEffectForceActiveFlag is clear. It zeroes a local offset, and if
 * not in alt view and a shot effect is pending (D_80030E58), clears the pending flag and spawns the
 * type-9 track particle at the channel-0 effect offset; then starts camera motion 0xF0 and, when state
 * 9 is inactive and no music/sway condition holds, calls the empty stub func_80109DB4(1) (kept: origi
 */
void trigger_shot_camera_motion_240(void) {
    char zeroOffset[0x10];

    if (!(gInputHeld & 0x100) || ((get_state_value(9) == 0) && (gCameraMotionSlot0Counter >= 0x29) && (gEffectForceActiveFlag == 0))) {
        setMem(zeroOffset, 0, 0xC);
        if ((gAltViewActive == 0) && (D_80030E58 != 0)) {
            D_80030E58 = 0;
            spawn_camera_motion_particle(zeroOffset, &gChannel0EffectOffset, 9);
        }
        start_motion(&gCamera, &gCameraMotion, 0xF0, 0xA, 0x46, 0);
        if ((get_state_value(9) == 0) && (sound_effect_suppression_active() == 0)) {
            func_80109DB4(1);
        }
    }
}

