/* machine draft (m2c) for gcc-2.7.2-kmc -G0 -mips3 -mgp32 -mfp32 -O2, tried by autopilot */
#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;



#define M2C_CARRY 0

#endif

M2C_UNK draw_gauge_column_span(M2C_UNK *, f32, f32, f32, s32); /* extern */
extern u16 gGauge2Red;
extern u16 gGauge2Green;
extern u16 gGauge2Blue;
extern u16 gGauge3Red;
extern u16 gGauge3Green;
extern u16 gGauge3Blue;
extern M2C_UNK gGaugeColumnTable;
extern M2C_UNK gLevelGaugeState;

/**
 * Draws the level gauge into the frame buffer as three spans over a 10000 range: 0..current (field at
 * +0x80) in the gauge3 colour, current..previous (+0x78) in the gauge2 colour, and previous..10000 in
 * colour 0, using gGaugeColumnTable to map positions to columns.
 */
void draw_level_gauge_segments(void) {
  s8 *gaugeState;
    gaugeState = (s8 *)(&gLevelGaugeState);
    if ((*(s32 *)(gaugeState + (0x80))) != 0) {
        draw_gauge_column_span(&gGaugeColumnTable, 10.0f, 0.0f, (f32) (*(s32 *)((s8 *)(&gLevelGaugeState) + (0x80))), (((gGauge3Red << 8) & ~0x7FF) | ((gGauge3Green * 8) & 0x7C0) | (((u16) gGauge3Blue >> 2) & 0x3E) | 1) & 0xFFFF);
    }
    if ((*(s32 *)((s8 *)(&gLevelGaugeState) + (0x80))) != (*(s32 *)((s8 *)(&gLevelGaugeState) + (0x78)))) {
        draw_gauge_column_span(&gGaugeColumnTable, 10.0f, (f32) (*(s32 *)((s8 *)(&gLevelGaugeState) + (0x80))), (f32) (*(s32 *)((s8 *)(&gLevelGaugeState) + (0x78))), (((gGauge2Red << 8) & ~0x7FF) | ((gGauge2Green * 8) & 0x7C0) | (((u16) gGauge2Blue >> 2) & 0x3E) | 1) & 0xFFFF);
    }
    if ((*(s32 *)((s8 *)(&gLevelGaugeState) + (0x78))) != 0x2710) {
        draw_gauge_column_span(&gGaugeColumnTable, 10.0f, (f32) (*(s32 *)((s8 *)(&gLevelGaugeState) + (0x78))), 10000.0f, 0);
    }
}

