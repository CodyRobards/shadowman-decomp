/* adapted from similar verified C in update_fourth_level_gauge in Shadowman (matched), with its names changed by decompdecomp */
typedef struct { char pad0[0x14]; s32 flags; char pad18[8]; s32 gaugeEnabled; s32 gaugeValue; char pad38[48]; s32 resetTimer; } S8026;
extern S8026 gLevelGaugeState;
extern s32 gThirdLevelGaugeEnabled;
void draw_third_level_gauge_value(s32);

/**
 * Timers the third level gauge (slot at +0x20/+0x24 in gLevelGaugeState,
 * gated by flags bit 2, value 4). If the reset timer is pending or bit 2
 * is clear, the slot is reset to enabled with value 0xB4 and the reset
 * timer is cleared; otherwise (and also on the reset path when bit 2 is
 * set) the value is counted down by one and the slot is disabled when it
 * goes negative. While enabled, the gauge value is drawn. Returns 1.
 * Called from update_level_gauges.
 */
s32 update_third_level_gauge(s32 drawArg) {
    S8026 *state = &gLevelGaugeState;
    if (state->resetTimer != 0 || !(state->flags & 4)) {
        state->gaugeEnabled = 1;
        state->resetTimer = 0;
        state->gaugeValue = 0xB4;
        if (state->flags & 4) goto l;
    } else {
l:
        gLevelGaugeState.gaugeValue = gLevelGaugeState.gaugeValue - 1;
        if (gLevelGaugeState.gaugeValue < 0) gLevelGaugeState.gaugeEnabled = 0;
    }
    if (gThirdLevelGaugeEnabled == 1) draw_third_level_gauge_value(drawArg);
    return 1;
}
