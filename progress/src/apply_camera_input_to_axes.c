extern s32 gInputHeld;
extern f32 gMotionAccumX;
extern f32 gMotionAccumZ;
extern f32 gCameraInputAxisRateX;
extern f32 gCameraInputAxisRateZ;

void apply_camera_input_to_axes(void) {
    if (gInputHeld & 1) {
        gMotionAccumZ = gCameraInputAxisRateZ;
    } else if (gInputHeld & 2) {
        gMotionAccumZ = -gCameraInputAxisRateZ;
    }
    if (gInputHeld & 8) {
        gMotionAccumX = gCameraInputAxisRateX;
    } else if (gInputHeld & 4) {
        gMotionAccumX = -gCameraInputAxisRateX;
    }
}

