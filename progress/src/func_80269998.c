/* identical to draw_first_level_gauge1_segments_alt (matched), with its names changed by decompdecomp */
extern u8 D_80030F28[];
extern u16 gGauge1Red, gGauge1Green, gGauge1Blue;
extern struct { char pad[0x6C]; s32 a; s32 b; } gLevelGaugeState;
void draw_gauge_column_span(void *, f32, f32, f32, s32);

void func_80269998(void) {
    if (gLevelGaugeState.b != 0) {
        draw_gauge_column_span(D_80030F28, 10.0f, 0.0f, (f32)gLevelGaugeState.b,
            (((gGauge1Red << 8) & ~0x7FF) | ((gGauge1Green << 3) & 0x7C0) | ((gGauge1Blue >> 2) & 0x3E) | 1) & 0xFFFF);
    }
    if (gLevelGaugeState.b != gLevelGaugeState.a) {
        draw_gauge_column_span(D_80030F28, 10.0f, (f32)gLevelGaugeState.b, (f32)gLevelGaugeState.a, 0x2001);
    }
    if (gLevelGaugeState.a != 10000) {
        draw_gauge_column_span(D_80030F28, 10.0f, (f32)gLevelGaugeState.a, 10000.0f, 0);
    }
}

