extern s32 gInputHeld;
extern s16 gCameraMotion[];
extern s32 gCamera[];
void start_motion(void *, void *, s32, s32, s32, s32);

/**
 * While held-input bit 0x40 (gInputHeld) is down, (re)starts a motion on the camera object in motion
 * slot 2, selecting the motion by the slot's current motion id gCameraMotion[2]: state 1 restarts
 * motion 0xB (start frame 0xA, blend arg 0), state 0 restarts motion 0xA (start frame 0xA, blend arg
 * 0), state 4 starts motion 0x72 (start frame 0xA, blend arg 0x1E), and any other state starts motion
 * 0xA with blend arg 0xA. Motion ids and blend args are start_motion's newMotionId/startFrame/arg4
 * parameters; the exact button behind bit 0x40 is not pinned.
 */
void start_camera_held_motion(void) {
    if (gInputHeld & 0x40) {
        if (gCameraMotion[2] == 1) {
            start_motion(gCamera, gCameraMotion, 0xB, 0xA, 0, 2);
        } else if (gCameraMotion[2] == 0) {
            start_motion(gCamera, gCameraMotion, 0xA, 0xA, 0, 2);
        } else if (gCameraMotion[2] == 4) {
            start_motion(gCamera, gCameraMotion, 0x72, 0xA, 0x1E, 2);
        } else {
            start_motion(gCamera, gCameraMotion, 0xA, 0xA, 0xA, 2);
        }
    }
}

