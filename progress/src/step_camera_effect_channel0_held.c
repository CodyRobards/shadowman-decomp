extern s32 stop_sound(s32);
extern s32 start_motion(void *, void *, s32, s32, s32, s32);
extern s32 init_effect_channel(s32, s32);
extern s32 gInputHeld;
extern s32 D_80075500[];
extern u8 gCameraMotion[];
extern u8 gCamera[];

/**
 * Table-dispatched camera effect step for channel 0 (the held step after
 * begin_camera_effect_channel0; channel 1 has the neighbouring counterpart
 * step_camera_effect_channel1_held): while input bit 0x100 is held it starts
 * camera motion 0x104 in slot 0, then stops the channel-0 positional sound
 * held at D_80075500, clears that handle word, and resets effect channel 0
 * to effect 0.
 */
void step_camera_effect_channel0_held(void) {
    if (gInputHeld & 0x100) {
        start_motion(gCamera, gCameraMotion, 0x104, 0xA, 0x1E, 0);
    }
    if (D_80075500[0] != 0) {
        stop_sound(D_80075500[0]);
        D_80075500[0] = 0;
    }
    init_effect_channel(0, 0);
}
