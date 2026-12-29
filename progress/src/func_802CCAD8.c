extern s32 gInputHeld;
extern struct { char pad[0xA]; s16 f; } gCameraMotion;
extern char gCamera[];
void start_motion(void *, void *, int, int, int, int);

void func_802CCAD8(void) {
    if (gCameraMotion.f == 0) {
        if (!(gInputHeld & 0x80)) {
            start_motion(gCamera, &gCameraMotion, 0x2A, 0xA, 0x50, 2);
        } else {
            start_motion(gCamera, &gCameraMotion, 0x2B, 0xA, 0x50, 2);
        }
    }
}

