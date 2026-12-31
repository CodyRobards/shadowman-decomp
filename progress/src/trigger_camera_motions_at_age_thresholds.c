typedef struct { char pad[0x2A]; s16 slot0MotionAge; } CameraMotionState;
extern CameraMotionState gCameraMotion;
extern char gCamera[];
extern s32 gInputPressed;
s32 start_motion();
s32 init_effect_channel();

/**
 * Camera-motion callback (no direct callers; reached through a table).
 * Resets effect channel 0, then, once the camera's slot-0 motion has
 * aged at least 0x1C frames while input bit 0x100 is pressed, starts
 * motion 0xDB on the camera; once it has aged at least 0x65 frames it
 * starts motion 0xD4 instead. Both start at frame 0xA in slot 0.
 */
void trigger_camera_motions_at_age_thresholds(void) {
    init_effect_channel(0, 0);
    if (gCameraMotion.slot0MotionAge >= 0x1C) {
        if (gInputPressed & 0x100) {
            start_motion(gCamera, &gCameraMotion, 0xDB, 0xA, 0x14, 0);
        }
    }
    if (gCameraMotion.slot0MotionAge >= 0x65) {
        start_motion(gCamera, &gCameraMotion, 0xD4, 0xA, 0x78, 0);
    }
}
