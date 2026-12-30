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

/**
 * Camera stick-Y motion update, run each frame from update_camera_frame. With no held bit 0 it resets
 * D_8003A5E8 to the pool constant K0 and starts a camera motion: motion 0x46 when the current slot-2
 * motion is 8, otherwise motion 5. With bit 0 held it sets D_8003A5E8 from the adjusted stick Y
 * (gStickYPos plus K1, times K2), and when D_800458F0 is zero also writes D_8006A4F8 from that
 * adjusted value scaled by (D_8006A504 + 5) times K3. (K0..K3 are the ROM pool constants at
 * 0x2183AC..0x2183B8.)
 */
void update_camera_stick_motion(void) {
    f32 adjustedStickY;
    if (!(gInputHeld & 1)) {
        D_8003A5E8 = K0;
        if (gCameraMotion[2] == 8) {
            start_motion(gCamera, gCameraMotion, 0, 10, 0x46, 2);
        } else {
            start_motion(gCamera, gCameraMotion, 5, 10, 0, 2);
        }
    } else {
        adjustedStickY = gStickYPos + K1;
        D_8003A5E8 = adjustedStickY * K2;
        if (D_800458F0 == 0) {
            D_8006A4F8 = adjustedStickY * ((f32)(D_8006A504 + 5) * K3);
        }
    }
}

