s32 angle_difference_degrees(s32, s32);
extern f32 gCameraPitch;
extern f32 gCameraYaw;

/* Angle targets of a camera motion, pointed to at +0x10 of the entry this
 * check is handed: bit 8 of flags gates the pitch check against
 * targetPitch (+0x3C), bit 0x10 gates the yaw check against
 * 360 - targetYaw (+0x38). */
typedef struct {
    s32 flags;
    char pad04[0x34];
    s32 targetYaw;
    s32 targetPitch;
} MotionAngleTarget;

/* Entry handed to this check (callers pass their own $a0 straight through):
 * its angle-target object is at +0x10. */
typedef struct {
    char pad00[0x10];
    MotionAngleTarget *angleTarget;
} MotionAngleEntry;

/**
 * Camera-motion angle gate: returns 1 when the camera angles are within
 * 41 degrees (0x29) of this motion's targets. The pitch check runs only
 * when flags bit 8 is set (camera pitch vs targetPitch) and the yaw check
 * only when bit 0x10 is set (camera yaw vs 360 - targetYaw); either check
 * failing returns 0. Callers gate camera-motion triggers on this result.
 */
s32 is_camera_within_motion_angle_limits(MotionAngleEntry *motionEntry) {
    MotionAngleTarget *angleTarget = motionEntry->angleTarget;
    if (angleTarget->flags & 8) {
        if (angle_difference_degrees((s32)gCameraPitch, angleTarget->targetPitch) >= 0x29) return 0;
    }
    if (angleTarget->flags & 0x10) {
        if (angle_difference_degrees((s32)gCameraYaw, 0x168 - angleTarget->targetYaw) >= 0x29) return 0;
    }
    return 1;
}
