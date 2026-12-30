extern u8 gGaugeColumnTableAlt[];
extern u16 gGauge1Red, gGauge1Green, gGauge1Blue;
extern struct { char pad[0x6C]; s32 previousGaugeValue; s32 currentGaugeValue; } gLevelGaugeState;
void draw_gauge_column_span(void *, f32, f32, f32, s32);

/**
 * Draws the first level gauge's three spans (alternate-draw variant) into
 * the frame buffer over a 10000 range, using gGaugeColumnTableAlt: the
 * current value (+0x70) from zero in the gauge1 RGB colour, the span
 * between current and previous (+0x6C) in colour 0x2001, and the previous
 * value up to 10000 in colour 0. Called by the NULL-context first-gauge
 * draw routine (draw_first_level_gauge_alt).
 */
void draw_first_level_gauge1_segments_alt(void) {
    if (gLevelGaugeState.currentGaugeValue != 0) {
        draw_gauge_column_span(gGaugeColumnTableAlt, 10.0f, 0.0f, (f32)gLevelGaugeState.currentGaugeValue,
            (((gGauge1Red << 8) & ~0x7FF) | ((gGauge1Green << 3) & 0x7C0) | ((gGauge1Blue >> 2) & 0x3E) | 1) & 0xFFFF);
    }
    if (gLevelGaugeState.currentGaugeValue != gLevelGaugeState.previousGaugeValue) {
        draw_gauge_column_span(gGaugeColumnTableAlt, 10.0f, (f32)gLevelGaugeState.currentGaugeValue, (f32)gLevelGaugeState.previousGaugeValue, 0x2001);
    }
    if (gLevelGaugeState.previousGaugeValue != 10000) {
        draw_gauge_column_span(gGaugeColumnTableAlt, 10.0f, (f32)gLevelGaugeState.previousGaugeValue, 10000.0f, 0);
    }
}
