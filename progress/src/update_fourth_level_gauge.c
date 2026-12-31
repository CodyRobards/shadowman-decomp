typedef struct { char pad0[0x14]; s32 flags; char pad18[0x18]; s32 gaugeEnabled; s32 gaugeValue; char pad38[0x2C]; s32 resetTimer; } S8026;
extern S8026 gLevelGaugeState;
extern s32 gFourthLevelGaugeEnabled;
void draw_fourth_level_gauge_value(s32);

/**
 * Timers the fourth level gauge (slot at +0x30/+0x34 in gLevelGaugeState,
 * gated by flags bit 0x10, reset timer at +0x64). If the reset timer is
 * pending or bit 0x10 is clear, the slot is reset to enabled with value
 * 0xB4 and the reset timer is cleared; otherwise (and also on the reset
 * path when bit 0x10 is set) the value is counted down by one and the slot
 * is disabled when it goes negative. While enabled, the gauge value is
 * drawn. Returns 1. Called from update_level_gauges.
 */
s32 update_fourth_level_gauge(s32 drawArg) {
    S8026 *state = &gLevelGaugeState;
    if (state->resetTimer != 0 || !(state->flags & 0x10)) {
        state->gaugeEnabled = 1;
        state->resetTimer = 0;
        state->gaugeValue = 0xB4;
        if (state->flags & 0x10) goto l;
    } else {
l:
        gLevelGaugeState.gaugeValue = gLevelGaugeState.gaugeValue - 1;
        if (gLevelGaugeState.gaugeValue < 0) gLevelGaugeState.gaugeEnabled = 0;
    }
    if (gFourthLevelGaugeEnabled == 1) draw_fourth_level_gauge_value(drawArg);
    return 1;
}
