typedef struct { char pad[8]; s16 x; char pad2[0x2a]; } E;
s32 start_motion();
s32 init_effect_channel();
extern E gLevels[];
extern s32 gLevelId;
extern char gCameraMotion[];
extern char gCamera[];
extern s32 gSlotRestoreMotionPending;

void restore_pending_camera_motion(void) {
    if (gSlotRestoreMotionPending != 0) {
        gSlotRestoreMotionPending = 0;
        init_effect_channel(0, 0);
        if (gLevels[gLevelId].x == 0) {
            start_motion(gCamera, gCameraMotion, 0xD7, 0xA, 0x28, 0);
        } else {
            start_motion(gCamera, gCameraMotion, 0xDD, 0xA, 0x28, 0);
        }
    }
}

