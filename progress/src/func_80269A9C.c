extern u16 gGauge2Red;
extern u16 gGauge2Green;
extern u16 gGauge2Blue;
extern char D_80030F34[];
extern s32 gLevelGaugeState[];

void draw_gauge_column_span(void *, f32, f32, f32, s32);

void func_80269A9C(void) {
    s32 *p = (s32 *)&gLevelGaugeState;
    if (((s32 *)((char *)p + 0x7C))[0] != 0) {
        draw_gauge_column_span(D_80030F34, 10.0f, 0.0f, (f32)*(s32 *)((char *)p + 0x7C), 0xFF5);
    }
    if (*(s32 *)((char *)p + 0x7C) != *(s32 *)((char *)p + 0x78)) {
        draw_gauge_column_span(D_80030F34, 10.0f, (f32)*(s32 *)((char *)p + 0x7C), (f32)*(s32 *)((char *)p + 0x78),
            (((gGauge2Red << 8) & ~0x7FF) | ((gGauge2Green * 8) & 0x7C0) | (((u16)gGauge2Blue >> 2) & 0x3E) | 1) & 0xFFFF);
    }
    if (*(s32 *)((char *)p + 0x78) != 0x2710) {
        draw_gauge_column_span(D_80030F34, 10.0f, (f32)*(s32 *)((char *)p + 0x78), 10000.0f, 0);
    }
}
