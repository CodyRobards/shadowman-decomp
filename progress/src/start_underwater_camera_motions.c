void start_motion(void *, void *, s32, s32, s32, s32);
s32 camera_water_depth_above_first_limit();
extern s32 gInputHeld;
extern u16 gExternalMotionActive;
extern char gCameraMotion[];
extern struct { char pad[0x18]; s32 f18; } gCamera;

/**
 * Underwater camera motions: only when the water-depth check passes, clears gCamera's active-motion
 * field (+0x18), then starts camera motion 0x30 if an external motion is active, motion 0xA2 for one
 * held-button combination (0x24 pair or bit 0x800000), and motion 0xA3 for the other (0x28 pair or bit
 * 0x01000000), all at frame 0xA in slot 2.
 */
void start_underwater_camera_motions(void) {
    if (camera_water_depth_above_first_limit() != 0) {
        gCamera.f18 = 0;
        if (gExternalMotionActive != 0) {
            start_motion(&gCamera, gCameraMotion, 0x30, 0xA, 0x28, 2);
        }
        if (((gInputHeld & 0x24) == 0x24) || (gInputHeld & 0x800000)) {
            start_motion(&gCamera, gCameraMotion, 0xA2, 0xA, 0x2D, 2);
        }
        if (((gInputHeld & 0x28) == 0x28) || (gInputHeld & 0x01000000)) {
            start_motion(&gCamera, gCameraMotion, 0xA3, 0xA, 0x2D, 2);
        }
    }
}

