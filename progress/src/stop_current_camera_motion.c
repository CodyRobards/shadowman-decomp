void start_motion(void *object, void *motionState, s32 newMotionId, s32 startFrame, s32 arg4, s32 slot);
extern s32 gCameraMotion;
extern s32 gCamera;

/**
 * Stops the camera's current motion: start_motion with motion id -1
 * clears slot 0 (start frame 10, arg4 0).
 */
void stop_current_camera_motion(void) {
    start_motion(&gCamera, &gCameraMotion, -1, 10, 0, 0);
}
