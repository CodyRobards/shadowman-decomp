extern s32 stop_sound(s32);
extern s32 start_motion(void *, void *, s32, s32, s32, s32);
extern s32 init_effect_channel(s32, s32);
extern s32 gInputHeld;
extern s32 D_80075500[];
extern u8 gCameraMotion[];
extern u8 gCamera[];

/**
 * Table-dispatched camera effect step for channel 1 (the step after begin_camera_effect_channel1;
 * channel 0 has the neighbouring counterpart): while input bit 0x200 is held it starts camera motion
 * 0x105 in slot 1, then stops the channel-1 positional sound held at D_80075500+4, clears that handle
 * word, and resets effect channel 1 to effect 0.
 */
void step_camera_effect_channel1_held(void) {
    if (gInputHeld & 0x200) {
        start_motion(gCamera, gCameraMotion, 0x105, 0xA, 0x1E, 1);
    }
    if (D_80075500[1] != 0) {
        stop_sound(D_80075500[1]);
        D_80075500[1] = 0;
    }
    init_effect_channel(1, 0);
}

