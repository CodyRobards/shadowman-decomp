typedef struct { char pad[4]; void *channel1SoundHandle; } CamEffectSoundState2FC;
void *play_sound_at();
void init_effect_channel();
s32 start_motion();
extern CamEffectSoundState2FC D_80075500;
extern s32 gInputHeld;
extern char gCameraPos[];
extern char gCamera[];
extern char gCameraMotion[];
extern s16 D_00216C56;

/**
 * Table-dispatched effect step for camera effect channel 1 (the channel-0
 * counterpart is the neighbouring step using motion 0x106 in slot 0).
 * Ensures the positional sound at the camera position is playing - the
 * handle is kept in the +4 word at D_80075500 and the sound id is the ROM
 * s16 at 0x216C56 - initialises effect channel 1 with starting effect 1,
 * and, while input bit 0x200 is not held, starts camera motion 0x107 in
 * slot 1 (start frame 0xA, value 0x78) and resets channel 1 to effect 0.
 */
void begin_camera_effect_channel1(void) {
    if (D_80075500.channel1SoundHandle == 0) {
        D_80075500.channel1SoundHandle = play_sound_at(gCameraPos, 0x7F, D_00216C56);
    }
    init_effect_channel(1, 1);
    if (!(gInputHeld & 0x200)) {
        start_motion(gCamera, gCameraMotion, 0x107, 0xA, 0x78, 1);
        init_effect_channel(1, 0);
    }
}
