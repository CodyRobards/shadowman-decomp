typedef struct { char p0[4]; s16 idx; } S;
extern s32 gInputHeld;
extern S gCameraMotion;
extern char gCamera[];
s32 camera_path_clear();
s32 start_motion(void *, void *, s32, s32, s32, s32);

void func_802CB040(void) {
    if ((gInputHeld & 1) && (camera_path_clear() != 0)) {
        if (gCameraMotion.idx == 0x4B) {
            start_motion(gCamera, &gCameraMotion, 0x47, 0xA, 0x28, 2);
        }
        if (gCameraMotion.idx == 0x4C) {
            start_motion(gCamera, &gCameraMotion, 0x48, 0xA, 0x28, 2);
        }
    }
}

