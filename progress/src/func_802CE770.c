typedef struct { int a; int b; } P;
extern s32 gInputHeld;
extern P gCameraEffectSounds;
extern char gCameraMotion[];
extern char gCamera[];
extern char gCameraPos[];
extern u8 gEffectChannel1Index;
void stop_sound(int);
void start_motion();
void init_effect_channel(int, int);
void play_indexed_sound(char *, int);

void func_802CE770(void) {
    if (!(gInputHeld & 0x200)) {
        if (gEffectChannel1Index != 0) {
            if (gCameraEffectSounds.b != 0) {
                stop_sound(gCameraEffectSounds.b);
                gCameraEffectSounds.b = 0;
            }
            play_indexed_sound(gCameraPos, 0x23);
        }
        init_effect_channel(1, 0);
        start_motion(gCamera, gCameraMotion, 0xED, 0xA, 0x46, 1);
    }
}

