extern int gActorSlots[];
extern char gCameraMotion[];
extern char gCamera[];
s32 start_motion();

void func_802CF418(void) {
    if (gActorSlots[1] == 6) {
        start_motion(gCamera, gCameraMotion, 0x10A, 0xA, 0x28, 0);
    } else if (gActorSlots[5] == 6) {
        start_motion(gCamera, gCameraMotion, 0x10B, 0xA, 0x28, 1);
    }
}

