void start_motion(void *, void *, s32, s32, s32, s32);
void init_effect_channel(s32, s32);
extern s32 gInputPressed;
extern u8 gCamera[];
extern struct { u8 pad[0x44]; u8 *p; } gCameraMotion;

/**
 * Input-gated camera effect step: while the 0x200 bit of gInputPressed is set it (re)starts camera
 * motion 0xFB on gCamera/gCameraMotion (args 10, 0x32, 1) and stores the ROM float at 0x218844 into
 * the motion data field at gCameraMotion.p+0x20C; when the bit is clear it reinitialises effect
 * channel 1 with effect 0 via init_effect_channel(1, 0).
 */
void trigger_camera_motion_from_pressed_input(void) {
    if (gInputPressed & 0x200) {
        start_motion(gCamera, &gCameraMotion, 0xFB, 0xA, 0x32, 1);
        *(f32 *)(gCameraMotion.p + 0x20C) = *(f32 *)0x218844;
    } else {
        init_effect_channel(1, 0);
    }
}

