/* Camera-effect sound state: `soundHandle` is the playing camera-effect
 * sound on this pair (stopped and cleared below); the first word is not
 * used by this function. */
typedef struct { int unused0; int soundHandle; } CameraEffectSounds;
extern s32 gInputHeld;
extern CameraEffectSounds gCameraEffectSounds;
extern char gCameraMotion[];
extern char gCamera[];
extern char gCameraPos[];
extern u8 gEffectChannel1Index;
void stop_sound(int);
void start_motion();
void init_effect_channel(int, int);
void play_indexed_sound(char *, int);

/**
 * Shot camera-motion trigger for motion 237, one of a table-driven family
 * (cf. trigger_shot_camera_motion_240/243/246) with no direct callers.
 * While input bit 0x200 is not held: if effect channel 1 currently has an
 * effect index, stop its camera-effect sound (if any) and play indexed
 * sound 0x23 at the camera position; then reset effect channel 1 to
 * effect 0 and start camera motion 0xED in motion slot 1 (start frame
 * 0xA, argument 0x46).
 */
void trigger_shot_camera_motion_237(void) {
    if (!(gInputHeld & 0x200)) {
        if (gEffectChannel1Index != 0) {
            if (gCameraEffectSounds.soundHandle != 0) {
                stop_sound(gCameraEffectSounds.soundHandle);
                gCameraEffectSounds.soundHandle = 0;
            }
            play_indexed_sound(gCameraPos, 0x23);
        }
        init_effect_channel(1, 0);
        start_motion(gCamera, gCameraMotion, 0xED, 0xA, 0x46, 1);
    }
}
