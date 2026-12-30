extern s32 gInputHeld;
extern s16 gCameraMotion[];
extern s32 gCamera[];
void start_motion(void *, void *, s32, s32, s32, s32);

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

