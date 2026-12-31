typedef struct { char pad0[0x14]; s32 flags; char pad18[0x20]; s32 gaugeEnabled; s32 gaugeValue; char pad40[0x20]; s32 resetTimer; } S8026b;
extern S8026b gLevelGaugeState;
extern void draw_first_level_gauge_value(s32);

/**
 * Timers the fifth level gauge (slot at +0x38/+0x3C in gLevelGaugeState,
 * gated by flags bit 2). If the reset timer is pending or bit 2 is clear,
 * the slot is reset to enabled with value 0xB4 and the reset timer is
 * cleared; otherwise (and also on the reset path when bit 2 is set) the
 * value is counted down by one and the slot is disabled when it goes
 * negative. While enabled, the gauge value is drawn. Returns the enabled
 * flag. Called from update_level_gauges.
 */
s32 update_fifth_level_gauge_timer(s32 drawArg) {
    S8026b *state = &gLevelGaugeState;
    if (state->resetTimer != 0 || !(state->flags & 2)) {
        state->gaugeEnabled = 1;
        state->resetTimer = 0;
        state->gaugeValue = 0xB4;
        if (state->flags & 2) goto l;
    } else {
    l:
        gLevelGaugeState.gaugeValue = gLevelGaugeState.gaugeValue - 1;
        if (gLevelGaugeState.gaugeValue < 0) gLevelGaugeState.gaugeEnabled = 0;
    }
    if (gLevelGaugeState.gaugeEnabled == 1) draw_first_level_gauge_value(drawArg);
    return gLevelGaugeState.gaugeEnabled;
}
