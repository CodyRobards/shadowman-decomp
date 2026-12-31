typedef struct { char pad[8]; s16 alternateCameraMotion; char pad2[0x2a]; } LevelEntry;
s32 start_motion();
s32 init_effect_channel();
extern LevelEntry gLevels[];
extern s32 gLevelId;
extern char gCameraMotion[];
extern char gCamera[];
extern s32 gSlotRestoreMotionPending;

/**
 * Applies a pending slot-restore camera motion: if requested, clears the
 * request, resets effect channel 0, and starts the camera motion selected
 * by the current level (motion 215 normally, 221 for alternate-motion levels).
 */
void restore_pending_camera_motion(void) {
    if (gSlotRestoreMotionPending != 0) {
        gSlotRestoreMotionPending = 0;
        init_effect_channel(0, 0);
        if (gLevels[gLevelId].alternateCameraMotion == 0) {
            start_motion(gCamera, gCameraMotion, 0xD7, 0xA, 0x28, 0);
        } else {
            start_motion(gCamera, gCameraMotion, 0xDD, 0xA, 0x28, 0);
        }
    }
}
