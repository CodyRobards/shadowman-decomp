extern s32 gInputHeld;
extern struct { char pad[0xA]; s16 slot2MotionArg; } gCameraMotion;
extern char gCamera[];
void start_motion(void *, void *, int, int, int, int);

/**
 * Starts camera motion 0x2A in slot 2 (frame 0xA, argument 0x50), or
 * motion 0x2B instead when input bit 0x80 is held, but only while the
 * slot-2 motion argument field at gCameraMotion+0xA is still zero.
 * Called through a pointer, so it has no direct callers.
 */
void maybe_start_camera_motion_2A_2B_from_input(void) {
    if (gCameraMotion.slot2MotionArg == 0) {
        if (!(gInputHeld & 0x80)) {
            start_motion(gCamera, &gCameraMotion, 0x2A, 0xA, 0x50, 2);
        } else {
            start_motion(gCamera, &gCameraMotion, 0x2B, 0xA, 0x50, 2);
        }
    }
}
