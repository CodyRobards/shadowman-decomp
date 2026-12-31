extern s32 gInputHeld;
extern f32 gMotionAccumX;
extern f32 gMotionAccumZ;
extern f32 gCameraInputAxisRateX;
extern f32 gCameraInputAxisRateZ;

void update_camera_axis_speeds_from_input(void) {
    if (gInputHeld & 1) {
        gMotionAccumZ = gCameraInputAxisRateZ;
    } else if (gInputHeld & 2) {
        gMotionAccumZ = -gCameraInputAxisRateZ;
    }
    if (gInputHeld & 8) {
        gMotionAccumX = gCameraInputAxisRateX * *(f32 *)0x218538;
    } else if (gInputHeld & 4) {
        gMotionAccumX = -gCameraInputAxisRateX * *(f32 *)0x21853C;
    }
}

