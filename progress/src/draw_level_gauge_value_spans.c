extern u16 gGauge2Red;
extern u16 gGauge2Green;
extern u16 gGauge2Blue;
extern char D_80030F34[];
extern s32 gLevelGaugeState[];

void draw_gauge_column_span(void *, f32, f32, f32, s32);

/**
 * Draws the value spans of the level gauge into its framebuffer (the middle
 * step of draw_first_level_gauge, between the base sprite and the segment
 * draws), on a 0..10000 scale with width 10.0f: the span from 0 to the
 * +0x7C value in colour 0xFF5 (only when that value is nonzero), the span
 * between the +0x7C and +0x78 values in the packed gGauge2 RGB colour (only
 * when they differ), and the remaining span from the +0x78 value to 10000 in
 * black (only when +0x78 is not already 10000).
 */
void draw_level_gauge_value_spans(void) {
    s32 *gaugeState = (s32 *)&gLevelGaugeState;
    if (((s32 *)((char *)gaugeState + 0x7C))[0] != 0) {
        draw_gauge_column_span(D_80030F34, 10.0f, 0.0f, (f32)*(s32 *)((char *)gaugeState + 0x7C), 0xFF5);
    }
    if (*(s32 *)((char *)gaugeState + 0x7C) != *(s32 *)((char *)gaugeState + 0x78)) {
        draw_gauge_column_span(D_80030F34, 10.0f, (f32)*(s32 *)((char *)gaugeState + 0x7C), (f32)*(s32 *)((char *)gaugeState + 0x78),
            (((gGauge2Red << 8) & ~0x7FF) | ((gGauge2Green * 8) & 0x7C0) | (((u16)gGauge2Blue >> 2) & 0x3E) | 1) & 0xFFFF);
    }
    if (*(s32 *)((char *)gaugeState + 0x78) != 0x2710) {
        draw_gauge_column_span(D_80030F34, 10.0f, (f32)*(s32 *)((char *)gaugeState + 0x78), 10000.0f, 0);
    }
}
