extern s32 gInputHeld;
extern f32 gMotionAccumX;
extern f32 gMotionAccumZ;
extern f32 gCameraInputAxisRateX;
extern f32 gCameraInputAxisRateZ;

/**
 * Feeds held camera input into the motion accumulators: input bit1 sets the Z accumulator to
 * +gCameraInputAxisRateZ (bit2: -rate) and bit8 sets the X accumulator to +gCameraInputAxisRateX
 * (bit4: -rate), called by the camera fall/contact turn-motion updates.
 */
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

