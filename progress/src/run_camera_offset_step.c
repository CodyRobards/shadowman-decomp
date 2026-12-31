extern s32 gCameraOffsetTimerX;
extern s32 gCameraOffsetTimerY;
extern s32 gCameraOffsetTimerZ;
extern f32 gCameraOffsetX;
extern f32 gCameraOffsetY;
extern f32 gCameraOffsetZ;

/**
 * Runs one camera-offset script step: selects an axis (0=X, 1=Y, 2=Z) and sets
 * that axis's timed camera offset to the step's offset value with the step's
 * duration as its timer (apply_camera_offset counts the timers down and zeroes
 * expired offsets). Returns the next step in the script.
 */
CameraOffsetStep *run_camera_offset_step(CameraOffsetStep *step) {
    CameraOffsetStep *currentStep = step;
    s32 axis = currentStep->axis;
    if (axis == 0) {
        gCameraOffsetX = step->offset;
        gCameraOffsetTimerX = step->duration;
    }
    if (axis == 1) {
        gCameraOffsetY = step->offset;
        gCameraOffsetTimerY = step->duration;
    }
    if (axis == 2) {
        gCameraOffsetZ = step->offset;
        gCameraOffsetTimerZ = step->duration;
    }
    return currentStep + 1;
}
