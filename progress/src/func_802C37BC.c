extern int start_motion(void *, void *, int, int, int, int);
extern int func_802C43C0();
extern int gInputHeld;
extern char gCameraMotion[];
extern char gCamera[];

void func_802C37BC(void) {
    if (!(gInputHeld & 2)) {
        if (func_802C43C0() != 0) {
            start_motion(gCamera, gCameraMotion, 1, 0xA, 0x4B, 2);
        } else {
            start_motion(gCamera, gCameraMotion, 0, 0xA, 0x4B, 2);
        }
    }
}

