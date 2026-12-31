extern s32 is_camera_within_motion_angle_limits(void);
extern u16 gCameraMotionMode;

s32 func_80243300(void) {
    s32 r = 0;
    if (is_camera_within_motion_angle_limits() == 1) {
        if (gCameraMotionMode & 0x400) r = 1;
    }
    return r;
}

