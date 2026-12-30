extern f32 D_80030F10;
extern s16 gGauge2Red;
extern s16 gGauge2Green;
extern s16 gGauge2Blue;
extern f32 gSpritePulseTimer;
extern char gLevelGaugeState[];
extern s32 D_80075AF4;

void set_state_value(s32 arg0, s32 arg1) {
    char *b = gLevelGaugeState;
    s32 *p = (s32 *)(b + arg0 * 4);
    if (p[27] == arg1) {
        gSpritePulseTimer = *(f32 *)0x20E1E4;
    } else {
        p[27] = arg1;
        gSpritePulseTimer = *(f32 *)0x20E1E8;
    }
    D_80075AF4 = 1;
    gGauge2Red = 0xFF;
    D_80030F10 = *(f32 *)0x20E1EC;
    gGauge2Green = 0;
    gGauge2Blue = 0xFF;
}

