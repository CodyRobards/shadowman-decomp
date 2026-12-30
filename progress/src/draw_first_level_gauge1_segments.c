extern u8 gGauge1ColumnTable[];
extern u16 gGauge1Red, gGauge1Green, gGauge1Blue;
extern struct { char pad[0x6C]; s32 previousGaugeValue; s32 currentGaugeValue; } gLevelGaugeState;
void draw_gauge_column_span(void *, f32, f32, f32, s32);

/**
 * Draws the three segments of the first level gauge's column (height
 * 10000) into gGauge1ColumnTable: from 0 to the current gauge value in
 * the gauge colour packed from gGauge1Red/Green/Blue, the span between
 * the current and previous values in colour 0x2001, and the remainder
 * from the previous value to 10000 in colour 0. Primary variant of
 * draw_first_level_gauge1_segments_alt.
 */
void draw_first_level_gauge1_segments(void) {
    if (gLevelGaugeState.currentGaugeValue != 0) {
        draw_gauge_column_span(gGauge1ColumnTable, 10.0f, 0.0f, (f32)gLevelGaugeState.currentGaugeValue,
            (((gGauge1Red << 8) & ~0x7FF) | ((gGauge1Green << 3) & 0x7C0) | ((gGauge1Blue >> 2) & 0x3E) | 1) & 0xFFFF);
    }
    if (gLevelGaugeState.currentGaugeValue != gLevelGaugeState.previousGaugeValue) {
        draw_gauge_column_span(gGauge1ColumnTable, 10.0f, (f32)gLevelGaugeState.currentGaugeValue, (f32)gLevelGaugeState.previousGaugeValue, 0x2001);
    }
    if (gLevelGaugeState.previousGaugeValue != 10000) {
        draw_gauge_column_span(gGauge1ColumnTable, 10.0f, (f32)gLevelGaugeState.previousGaugeValue, 10000.0f, 0);
    }
}
