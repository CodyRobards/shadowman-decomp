extern void start_motion(void *, void *, s32, s32, s32, s32);
extern s32 gInputHeld;
extern u32 gCameraMode;
extern u8 gCameraMotion[];
extern u8 gCamera[];
/**
 * When the camera mode is at least 3 and the held-input bits match either (gInputHeld & 0x68) == 0x28
 * or bit 0x1000000 is set, starts camera motion 0x33 at frame 0x28 in slot 2 on the camera object.
 * Sister of maybe_start_camera_motion_from_input (motion 0x32), with different input bits.
 */
void maybe_start_camera_motion_33_from_input(void) {
    if (gCameraMode >= 3) {
        if ((gInputHeld & 0x68) == 0x28) {
            start_motion(gCamera, gCameraMotion, 0x33, 0x28, 0x28, 2);
        } else if (gInputHeld & 0x1000000) {
            start_motion(gCamera, gCameraMotion, 0x33, 0x28, 0x28, 2);
        }
    }
}
