/* machine draft (m2c) for gcc-2.7.2-kmc -G0 -mips3 -mgp32 -mfp32 -O2, tried by autopilot */
#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

M2C_UNK draw_gauge_column_span(M2C_UNK *, f32, f32, f32, s32); /* extern */
extern M2C_UNK gAltLevelGaugeColumnTable;
extern M2C_UNK gLevelGaugeState;

/**
 * Draws the alt level gauge's value spans (middle step of
 * draw_first_level_gauge_alt), on the 0..10000 gauge scale: the span from 0
 * to the gauge value at +0x74 in colour 0xAF9, then, unless that value is
 * already 10000, the remaining span from the value to 10000 in colour 0.
 * The span width comes from the ROM float at 0x20E200.
 */
void draw_level_gauge_value_spans_alt(void) {
    M2C_UNK *gaugeState;
    f32 spanWidth;

    spanWidth = *(f32 *)0x20E200;
    gaugeState = &gLevelGaugeState;
    draw_gauge_column_span(&gAltLevelGaugeColumnTable, spanWidth, 0.0f, (f32) M2C_FIELD(gaugeState, s32 *, 0x74), 0xAF9);
    if (M2C_FIELD(gaugeState, s32 *, 0x74) != 0x2710) {
        draw_gauge_column_span(&gAltLevelGaugeColumnTable, spanWidth, (f32) M2C_FIELD(gaugeState, s32 *, 0x74), 10000.0f, 0);
    }
}
