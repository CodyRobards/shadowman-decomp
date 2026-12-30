extern u8 D_8007DB7F;
extern struct { char pad[0x6C]; s32 a; s32 b; } gLevelGaugeState;
extern s16 gGauge1Green;
extern f32 gSpritePulseTimer;
extern s32 D_80075AEC;

s32 func_80269DC8(s32 arg0) {
    s32 t;
    if (D_8007DB7F == 1) {
        return arg0;
    }
    t = gLevelGaugeState.b + arg0;
    gLevelGaugeState.b = t;
    if (t <= 0) {
        arg0 -= t;
        gLevelGaugeState.b = 0;
    } else {
        gGauge1Green = 0xFF;
        gSpritePulseTimer = *(f32 *)0x20E258;
        if (gLevelGaugeState.a < t) {
            arg0 -= t - gLevelGaugeState.a;
            gLevelGaugeState.b = gLevelGaugeState.a;
        }
    }
    if (arg0 != 0) {
        D_80075AEC = 1;
    }
    return arg0;
}

