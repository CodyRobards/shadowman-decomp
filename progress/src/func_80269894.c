extern u8 D_80030F4C[];
extern u16 gGauge1Red, gGauge1Green, gGauge1Blue;
extern struct { char pad[0x6C]; s32 a; s32 b; } gLevelGaugeState;
void func_8026A714(void *, f32, f32, f32, s32);

void func_80269894(void) {
    if (gLevelGaugeState.b != 0) {
        func_8026A714(D_80030F4C, 10.0f, 0.0f, (f32)gLevelGaugeState.b,
            (((gGauge1Red << 8) & ~0x7FF) | ((gGauge1Green << 3) & 0x7C0) | ((gGauge1Blue >> 2) & 0x3E) | 1) & 0xFFFF);
    }
    if (gLevelGaugeState.b != gLevelGaugeState.a) {
        func_8026A714(D_80030F4C, 10.0f, (f32)gLevelGaugeState.b, (f32)gLevelGaugeState.a, 0x2001);
    }
    if (gLevelGaugeState.a != 10000) {
        func_8026A714(D_80030F4C, 10.0f, (f32)gLevelGaugeState.a, 10000.0f, 0);
    }
}

