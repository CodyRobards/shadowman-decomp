typedef struct { char pad[0x2A]; s16 x; } T;
extern T gCameraMotion;
extern char gCamera[];
extern s32 gInputPressed;
s32 start_motion();
s32 init_effect_channel();

void trigger_camera_motions_at_age_thresholds(void) {
    init_effect_channel(0, 0);
    if (gCameraMotion.x >= 0x1C) {
        if (gInputPressed & 0x100) {
            start_motion(gCamera, &gCameraMotion, 0xDB, 0xA, 0x14, 0);
        }
    }
    if (gCameraMotion.x >= 0x65) {
        start_motion(gCamera, &gCameraMotion, 0xD4, 0xA, 0x78, 0);
    }
}

