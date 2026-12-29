extern void start_motion(void *, void *, s32, s32, s32, s32);
extern s32 gInputHeld;
extern u32 gCameraMode;
extern u8 gCameraMotion[];
extern u8 gCamera[];
void func_802BA6BC(void) {
    if (gCameraMode >= 3) {
        if ((gInputHeld & 0x64) == 0x24) {
            start_motion(gCamera, gCameraMotion, 0x32, 0x28, 0x28, 2);
        } else if (gInputHeld & 0x800000) {
            start_motion(gCamera, gCameraMotion, 0x32, 0x28, 0x28, 2);
        }
    }
}
