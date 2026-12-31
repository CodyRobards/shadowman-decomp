s32 play_sound_at(s32 *, s32, s16);
s32 start_motion(void *, void *, s32, s32, s32, s32);
s32 init_effect_channel(s32, s32);
extern s32 gInputHeld;
extern s32 D_80075500;
extern s32 gCameraMotion;
extern s32 gCamera;
extern s32 gCameraPos;
extern s16 D_216C56;

/**
 * Table-dispatched effect step for camera effect channel 0. Ensures the positional sound at the camera
 * position is playing (handle kept in the word at D_80075500, sound id the ROM s16 at 0x216C56),
 * initialises effect channel 0 with starting effect 1, and, while input bit 0x100 is not held, starts
 * camera motion 0x106 in slot 0 (start frame 0xA, value 0x78) and resets channel 0 to effect 0.
 */
void begin_camera_effect_channel0(void) {
    s32 *soundHandle;
    soundHandle = &D_80075500;
    if ((*soundHandle) == 0) {
        (*soundHandle) = play_sound_at(&gCameraPos, 0x7F, D_216C56);
    }
    init_effect_channel(0, 1);
    if (!(gInputHeld & 0x100)) {
        start_motion(&gCamera, &gCameraMotion, 0x106, 0xA, 0x78, 0);
        init_effect_channel(0, 0);
    }
}

