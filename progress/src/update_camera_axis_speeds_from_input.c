extern s32 gInputHeld;
extern f32 gMotionAccumX;
extern f32 gMotionAccumZ;
extern f32 gCameraInputAxisRateX;
extern f32 gCameraInputAxisRateZ;

/**
 * Sets the camera motion accumulator's Z and X speeds from held directional input: bit 1/2 set the Z
 * rate (positive/negative), bit 8/4 set the X rate scaled by the two ROM constants at
 * 0x218538/0x21853C. Called at the end of the per-frame camera motion handlers, before underwater
 * motion.
 */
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

