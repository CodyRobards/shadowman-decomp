typedef struct { s32 unk0; s16 state; } CameraMotionState2CC0;
extern u32 gInputHeld;
extern f32 gStickYPos;
extern CameraMotionState2CC0 gCameraMotion;
extern u8 gCamera[];
void start_motion();

/**
 * Starts camera action motions from held input (called each frame by
 * update_camera_lean_motion). While held bit 0 is set it picks, in order:
 * motion 0xA6 for the 0x24 button combination or held bit 23, motion 0xA7
 * for the 0x28 combination or held bit 24, motion 8 when the Y stick is
 * pushed below the ROM threshold, motions 2/3/4 for camera-motion states
 * 0/1/other, each started at frame 0xA in slot 2 with the arg4 shown in
 * the calls. Independently, while held bit 1 is set and neither the 0x24
 * nor the 0x28 combination is held, it starts motion 9.
 */
void update_camera_action_motion(void) {
    if (gInputHeld & 1) {
        if ((gInputHeld & 0x24) == 0x24 || (gInputHeld & 0x800000)) {
            start_motion(gCamera, &gCameraMotion, 0xA6, 0xA, 0xA, 2);
        } else if ((gInputHeld & 0x28) == 0x28 || (gInputHeld & 0x1000000)) {
            start_motion(gCamera, &gCameraMotion, 0xA7, 0xA, 0xA, 2);
        } else if (gStickYPos < *(f32 *)0x2183A0) {
            start_motion(gCamera, &gCameraMotion, 8, 0xA, 0x4B, 2);
        } else if (gCameraMotion.state == 0) {
            start_motion(gCamera, &gCameraMotion, 2, 0xA, 0, 2);
        } else if (gCameraMotion.state == 1) {
            start_motion(gCamera, &gCameraMotion, 3, 0xA, 0, 2);
        } else {
            start_motion(gCamera, &gCameraMotion, 4, 0xA, 0x4B, 2);
        }
    }
    if ((gInputHeld & 2) && (gInputHeld & 0x24) != 0x24 && (gInputHeld & 0x28) != 0x28) {
        start_motion(gCamera, &gCameraMotion, 9, 0xA, 0x28, 2);
    }
}
