s32 is_camera_within_motion_angle_limits(void);
extern s32 gInputHeld;
extern s32 gInputPressed;
extern s32 gTimedCameraOverrideState;
extern s32 D_800458F0;
extern s32 D_80045C40;
extern s32 gCameraModeIndex;
extern void *D_80075510;
extern s32 gCameraMotion;
extern s32 gUnderwater;
extern u8 D_8007DB9B;

/**
 * Returns 1 when this camera motion's trigger condition is met: its position check passes and (in
 * D_800458F0 mode) bit 0x400 of D_80045C40 is consumed, or (normally) button bit 0x400 was just
 * pressed while not underwater, not in camera mode 6, with no timed-camera override active; the goto
 * done path keeps the declaration-order matching.
 */
s32 is_camera_motion_button_triggered(void)
{
    s32 motionCheck;
    s32 triggered;
    u16 *motionWords;

    triggered = 0;
    motionCheck = is_camera_within_motion_angle_limits();
    if (motionCheck == 1) {
        if (D_800458F0 != 0) {
            if (D_80045C40 & 0x400) {
                D_80045C40 = D_80045C40 & ~0x400;
                triggered = 1;
            }
            return triggered;
        }
        if (D_8007DB9B != 0) {
            goto done;
        }
        if (gUnderwater == 0 && gCameraModeIndex != 6) {
            motionWords = (u16 *)&gCameraMotion;
            if (!(motionWords[0xE] & 4) && gTimedCameraOverrideState == 0 && !(gInputHeld & 0x8000)
                && *(s16 *)((s8 *)D_80075510 + 0x16) != motionCheck
                && (gInputPressed & 0x400)
                && (u32)(motionWords[2] - 0x76) >= 3U) {
                triggered = 1;
            }
        }
    }
done:
    return triggered;
}

