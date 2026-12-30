typedef struct { char pad[0x20C]; f32 field20C; } CameraMotionTarget;
typedef struct { char pad[0x44]; CameraMotionTarget *motionTarget; } CameraMotionState;
typedef struct { char pad[8]; s16 levelType; char pad2[0x2A]; } LevelEntryCDCFC;
extern LevelEntryCDCFC gLevels[];
extern s32 gInputHeld;
extern s32 gLevelId;
extern CameraMotionState gCameraMotion;
extern char gCamera[];
#define D_218820 (*(f32 *)0x218820)
void start_motion(void *, void *, s32, s32, s32, s32);
int get_state_value(int);
void call_effect_channel_handler(s32, s32);
void init_effect_channel(s32, s32);

/**
 * Camera behaviour callback driven by held input. It first services effect
 * channel 4 (handler with -10000, then init of channel 1). For level type 0
 * it starts motion 0xCB in slot 1 only when the held buttons are exactly
 * 0x200 within bits 0xA00, after setting the motion target's field20C to a
 * ROM float constant. For other level types, holding the 0x200 button
 * starts motion 0xD1 and returns if level gauge state 3 is nonzero;
 * otherwise it sets field20C the same way and starts motion 0xD2.
 */
void update_input_camera_motion(void) {
    call_effect_channel_handler(4, -0x2710);
    init_effect_channel(1, 0);
    if (gLevels[gLevelId].levelType == 0) {
        if ((gInputHeld & 0xA00) == 0x200) {
            gCameraMotion.motionTarget->field20C = D_218820;
            start_motion(gCamera, &gCameraMotion, 0xCB, 10, 0, 1);
        }
    } else if (gInputHeld & 0x200) {
        if (get_state_value(3) != 0) {
            start_motion(gCamera, &gCameraMotion, 0xD1, 10, 0, 1);
            return;
        }
        gCameraMotion.motionTarget->field20C = D_218820;
        start_motion(gCamera, &gCameraMotion, 0xD2, 10, 0, 1);
    }
}
