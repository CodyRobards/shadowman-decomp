typedef struct { s32 a; s16 b; } St802C2CC0;
extern u32 gInputHeld;
extern f32 gStickYPos;
extern St802C2CC0 gCameraMotion;
extern u8 gCamera[];
void start_motion();

void update_camera_action_motion(void) {
    if (gInputHeld & 1) {
        if ((gInputHeld & 0x24) == 0x24 || (gInputHeld & 0x800000)) {
            start_motion(gCamera, &gCameraMotion, 0xA6, 0xA, 0xA, 2);
        } else if ((gInputHeld & 0x28) == 0x28 || (gInputHeld & 0x1000000)) {
            start_motion(gCamera, &gCameraMotion, 0xA7, 0xA, 0xA, 2);
        } else if (gStickYPos < *(f32 *)0x2183A0) {
            start_motion(gCamera, &gCameraMotion, 8, 0xA, 0x4B, 2);
        } else if (gCameraMotion.b == 0) {
            start_motion(gCamera, &gCameraMotion, 2, 0xA, 0, 2);
        } else if (gCameraMotion.b == 1) {
            start_motion(gCamera, &gCameraMotion, 3, 0xA, 0, 2);
        } else {
            start_motion(gCamera, &gCameraMotion, 4, 0xA, 0x4B, 2);
        }
    }
    if ((gInputHeld & 2) && (gInputHeld & 0x24) != 0x24 && (gInputHeld & 0x28) != 0x28) {
        start_motion(gCamera, &gCameraMotion, 9, 0xA, 0x28, 2);
    }
}

