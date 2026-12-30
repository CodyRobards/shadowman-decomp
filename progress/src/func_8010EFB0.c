extern s32 D_80027410;
void new_audio_synth(void);

void func_8010EFB0(s32 arg0) {
    s32 *p;
    if (arg0 != 0) {
        p = &D_80027410;
    } else {
        p = &D_80027410;
    }
    if ((*p) == 0) {
        (*p) = arg0;
        new_audio_synth();
    }
}

