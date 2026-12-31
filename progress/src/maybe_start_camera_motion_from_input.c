extern void start_motion(void *, void *, s32, s32, s32, s32);
extern s32 gInputHeld;
extern u32 gCameraMode;
extern u8 gCameraMotion[];
extern u8 gCamera[];
/**
 * When the camera mode is at least 3 and the held-input bits match either (gInputHeld & 0x64) == 0x24
 * or bit 0x800000 is set, starts camera motion 0x32 at frame 0x28 in slot 2 on the camera object
 * (start_motion itself ignores the request if that motion is already current).
 */
void maybe_start_camera_motion_from_input(void) {
    if (gCameraMode >= 3) {
        if ((gInputHeld & 0x64) == 0x24) {
            start_motion(gCamera, gCameraMotion, 0x32, 0x28, 0x28, 2);
        } else if (gInputHeld & 0x800000) {
            start_motion(gCamera, gCameraMotion, 0x32, 0x28, 0x28, 2);
        }
    }
}
