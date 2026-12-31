void start_motion(void *, void *, s32, s32, s32, s32);
void init_effect_channel(s32, s32);
extern s32 gInputPressed;
extern u8 gCamera[];
extern struct { u8 pad[0x44]; u8 *p; } gCameraMotion;

/**
 * If pressed-input bit 0x200 is set, stores the ROM float at 0x21883C into the camera motion state's
 * +0x20C field and starts camera motion 0xF5 (frame 0xA, slot 1); otherwise initialises effect channel
 * 1 with effect index 0.
 */
void camera_motion_trigger_or_effect_channel_init(void) {
    if (gInputPressed & 0x200) {
        *(f32 *)(gCameraMotion.p + 0x20C) = *(f32 *)0x21883C;
        start_motion(gCamera, &gCameraMotion, 0xF5, 0xA, 0x14, 1);
    } else {
        init_effect_channel(1, 0);
    }
}

