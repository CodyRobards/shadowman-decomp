extern s32 gInputHeld;
extern f32 gStickYPos;
extern f32 D_8003A5E8;
extern s32 D_800458F0;
extern s32 D_8006A4F8;
extern s32 D_8006A504;
extern s16 gCameraMotion[];
extern char gCamera[];
void start_motion(void *, void *, s32, s32, s32, s32);
#define K0 (*(f32 *)0x2183AC)
#define K1 (*(f32 *)0x2183B0)
#define K2 (*(f32 *)0x2183B4)
#define K3 (*(f32 *)0x2183B8)

void update_camera_stick_motion(void) {
    f32 f;
    if (!(gInputHeld & 1)) {
        D_8003A5E8 = K0;
        if (gCameraMotion[2] == 8) {
            start_motion(gCamera, gCameraMotion, 0, 10, 0x46, 2);
        } else {
            start_motion(gCamera, gCameraMotion, 5, 10, 0, 2);
        }
    } else {
        f = gStickYPos + K1;
        D_8003A5E8 = f * K2;
        if (D_800458F0 == 0) {
            D_8006A4F8 = f * ((f32)(D_8006A504 + 5) * K3);
        }
    }
}

