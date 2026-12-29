extern s32 gInputHeld, gCameraMotion, gCamera;
s32 start_motion(s32 *, s32 *, s32, s32, s32, s32);
s32 func_802C392C();
void func_802C3BC0(void) {
    func_802C392C();
    if (gInputHeld & 0x20) {
        if (gInputHeld & 4) {
            start_motion(&gCamera, &gCameraMotion, 0x32, 10, 25, 2);
        } else if (gInputHeld & 8) {
            start_motion(&gCamera, &gCameraMotion, 0x33, 10, 25, 2);
        }
    } else if (gInputHeld & 4) {
        start_motion(&gCamera, &gCameraMotion, 6, 10, 75, 2);
    } else if (gInputHeld & 8) {
        start_motion(&gCamera, &gCameraMotion, 7, 10, 75, 2);
    }
    if (gInputHeld & 0x800000) {
        start_motion(&gCamera, &gCameraMotion, 0x32, 10, 25, 2);
    } else if (gInputHeld & 0x1000000) {
        start_motion(&gCamera, &gCameraMotion, 0x33, 10, 25, 2);
    }
}
