extern s32 gInputPressed;
extern s32 gActorSlots[];
extern s32 gCameraMotion;
extern s32 gCamera;
void start_motion(s32 *, s32 *, s32, s32, s32, s32);

void func_802C9AC8(void) {
    if (gInputPressed & 0x80) {
        start_motion(&gCamera, &gCameraMotion, 0x59, 0xA, 0x28, 2);
    }
    if (gActorSlots[6] == 0) {
        start_motion(&gCamera, &gCameraMotion, 0x37, 0xA, 0x28, 2);
    }
    if (gActorSlots[2] != 0) {
        start_motion(&gCamera, &gCameraMotion, 0x59, 0xA, 0x28, 2);
    }
}

