s32 sound_effect_suppression_active();
s32 func_80109DB4();
s32 setMem();
s32 start_motion();
s32 get_state_value();
s32 spawn_camera_motion_particle();
extern s32 gInputHeld;
extern u8 D_80030E58;
extern char gChannel1EffectOffset[];
extern s32 gAltViewActive;
extern char gCameraMotion[];
extern s16 D_8007552C;
extern char gCamera[];
extern u8 gEffectForceActiveFlag;

/**
 * Shot camera-motion trigger (variant starting motion 0xF3 in slot 1):
 * runs when fire button bit 0x200 is not held, or when state 9 is
 * inactive, the camera-motion counter at gCameraMotion+0x14
 * (D_8007552C) has reached 0x29 and the effect force-active byte
 * gEffectForceActiveFlag is clear. It zeroes a local offset, and if not in alt
 * view and a shot effect is pending (D_80030E58), clears the flag and
 * spawns the type-0xD track particle at that zero offset; then, when
 * state 9 is inactive and no music/sway condition holds, calls
 * func_80109DB4(1), and starts camera motion 0xF3.
 */
void trigger_shot_camera_motion_243(void) {
    char zeroOffset[0x10];

    if (!(gInputHeld & 0x200) || ((get_state_value(9) == 0) && (D_8007552C >= 0x29) && (gEffectForceActiveFlag == 0))) {
        setMem(zeroOffset, 0, 0xC);
        if ((gAltViewActive == 0) && (D_80030E58 != 0)) {
            D_80030E58 = 0;
            spawn_camera_motion_particle(zeroOffset, gChannel1EffectOffset, 0xD);
        }
        if ((get_state_value(9) == 0) && (sound_effect_suppression_active() == 0)) {
            func_80109DB4(1);
        }
        start_motion(gCamera, gCameraMotion, 0xF3, 0xA, 0x46, 1);
    }
}
