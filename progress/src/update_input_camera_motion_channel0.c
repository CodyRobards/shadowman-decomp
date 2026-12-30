typedef struct { char pad[8]; s16 levelType; char pad2[0x34-0xA]; } LevelEntry;
typedef struct { char pad[0x44]; char *motionTarget; } CameraMotionState;
typedef struct { char pad[0x14C]; f32 field14C; } CameraMotionTarget;
extern LevelEntry gLevels[];
extern s32 gInputHeld;
extern s32 gLevelId;
extern char gCameraMotion[];
extern char gCamera[];
#define D_218824 (*(f32 *)0x218824)
void call_effect_channel_handler(s32, s32);
s32 get_state_value(s32);
void init_effect_channel(s32, s32);
void start_motion(char *, char *, s32, s32, s32, s32);

/**
 * Camera behaviour callback driven by held input (table-dispatched, like its
 * twin update_input_camera_motion). It first services effect channel 0
 * (handler 4 with -10000, then init of channel 0). For level type 0 it starts
 * motion 0xD7 in slot 0 only when bit 0x100 is held and bit 0x800 is clear,
 * after setting the camera-motion target's field14C to a ROM float constant.
 * For other level types, holding 0x100 starts motion 0xDD and returns if
 * level gauge state 3 is nonzero; otherwise it sets field14C the same way
 * and starts motion 0xDE.
 */
void update_input_camera_motion_channel0(void) {
    call_effect_channel_handler(4, -0x2710);
    init_effect_channel(0, 0);
    if (gLevels[gLevelId].levelType == 0) {
        if ((gInputHeld & 0x900) == 0x100) {
            ((CameraMotionTarget *)((CameraMotionState *)gCameraMotion)->motionTarget)->field14C = D_218824;
            start_motion(gCamera, gCameraMotion, 0xD7, 0xA, 0, 0);
        }
    } else if (gInputHeld & 0x100) {
        if (get_state_value(3) != 0) {
            start_motion(gCamera, gCameraMotion, 0xDD, 0xA, 0, 0);
            return;
        }
        ((CameraMotionTarget *)((CameraMotionState *)gCameraMotion)->motionTarget)->field14C = D_218824;
        start_motion(gCamera, gCameraMotion, 0xDE, 0xA, 0, 0);
    }
}
