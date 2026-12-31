void start_motion(void *, void *, s32, s32, s32, s32);
void init_effect_channel(s32, s32);
extern s32 gInputPressed;
extern u8 gCamera[];
extern struct { u8 pad[0x44]; u8 *p; } gCameraMotion;

/**
 * Input-gated camera effect step (channel 0): while the 0x100 bit of gInputPressed is set it
 * (re)starts camera motion 0xF8 on gCamera/gCameraMotion (frame 10, arg 0x32, slot 0) and stores the
 * ROM float at 0x218840 into the motion-data field at gCameraMotion.p+0x14C; when the bit is clear it
 * reinitialises effect channel 0 via init_effect_channel(0, 0).
 */
void trigger_camera_motion_channel0_from_pressed_input(void) {
    if (gInputPressed & 0x100) {
        start_motion(gCamera, &gCameraMotion, 0xF8, 0xA, 0x32, 0);
        *(f32 *)(gCameraMotion.p + 0x14C) = *(f32 *)0x218840;
    } else {
        init_effect_channel(0, 0);
    }
}

