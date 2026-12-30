extern s32 gInputHeld;
extern s32 gMotionAccum;
extern f32 gMotionAccumY;
extern f32 gCameraInputAxisRateY;
extern s32 gFrameTicks;
extern char gContacts[];
extern char gCameraMotion[];
extern char gCamera[];
s32 start_motion();
s32 update_camera_axis_speeds_from_input();
s32 func_802C744C();

/**
 * Per-frame camera handler for one motion mode: resets the motion
 * accumulator when the slot-2 motion counter at +0x2E is zero, starts
 * slot-2 motion 0x12 (frame 0xA, length 0x28) when the camera Y position
 * (+0x10) is at/below its floor threshold and the counter is at least 7,
 * starts motion 0x12 with length 0x4B when the accumulator reaches 0x19,
 * and again (clamping camera Y to 0 first) when both contact fields are
 * nonzero. Then, while input bit 0x80 is held, sets the button-axis speed
 * (scaled once the frame counter reaches 3), and finally updates the
 * camera axis speeds from directional input.
 */
void trigger_camera_contact_motion(void) {
    char *motionState;
    char *contacts;
    motionState = gCameraMotion;
    if (*(s16 *)(motionState + 0x2e) == 0) gMotionAccum = 0;
    {
        char *camera = gCamera;
        if (*(f32 *)(camera + 0x10) <= *(f32 *)0x218540) {
            if (*(s16 *)(motionState + 0x2e) >= 7)
                start_motion(gCamera,gCameraMotion,0x12,0xA,0x28,2);
        }
    }
    if (gMotionAccum >= 0x19)
        start_motion(gCamera,gCameraMotion,0x12,0xA,0x4B,2);
    contacts = gContacts;
    if (*(s32 *)(contacts+0x420) != 0 && *(s16 *)(contacts+0x436) != 0) {
        char *camera = gCamera;
        if (*(f32 *)(camera+0x10) > 0.0f) *(f32 *)(camera+0x10)=0.0f;
        start_motion(gCamera,gCameraMotion,0x12,0xA,0x4B,2);
    }
    if (gInputHeld & 0x80) {
        if (gFrameTicks >= 3)
            gMotionAccumY = gCameraInputAxisRateY * *(f32 *)0x218544;
        else
            gMotionAccumY = gCameraInputAxisRateY;
    }
    update_camera_axis_speeds_from_input();
}
