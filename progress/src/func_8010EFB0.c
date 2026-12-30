extern s32 gSynthDriver;
void new_audio_synth(void);

void func_8010EFB0(s32 arg0) {
    s32 *p;
    if (arg0 != 0) {
        p = &gSynthDriver;
    } else {
        p = &gSynthDriver;
    }
    if ((*p) == 0) {
        (*p) = arg0;
        new_audio_synth();
    }
}

