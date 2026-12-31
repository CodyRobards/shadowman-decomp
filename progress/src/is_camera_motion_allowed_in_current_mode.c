extern s32 is_camera_within_motion_angle_limits(void);
extern u16 gCameraMotionMode;

/**
 * Camera-motion trigger gate called through a table: returns 1 when the camera is within this motion's
 * angle limits and bit 0x400 of gCameraMotionMode is set, 0 otherwise. The motion entry arrives in $a0
 * and is passed untouched to is_camera_within_motion_angle_limits, so the void signature is
 * deliberate.
 */
s32 is_camera_motion_allowed_in_current_mode(void) {
    s32 result = 0;
    if (is_camera_within_motion_angle_limits() == 1) {
        if (gCameraMotionMode & 0x400) result = 1;
    }
    return result;
}

