typedef struct LevelGaugeTimerState {
    char pad00[0x14];
    s32 flags;
    char pad18[0x10];
    s32 active;
    s32 timer;
    char pad30[0x2C];
    s32 pendingValue;
} LevelGaugeTimerState;
extern LevelGaugeTimerState gLevelGaugeState;
extern s32 gSecondGaugeMode;
void draw_level_gauge_counter(s32);

/**
 * Update the second level-gauge HUD element (flags bit 8), called by
 * update_level_gauges. When the pending value at +0x5C is nonzero or the
 * element is disabled (flags bit 8 clear), the element is marked active,
 * the pending value is cleared and the timer is reset to 180 (0xB4);
 * a still-enabled element then falls through the goto into the countdown,
 * which decrements the timer and clears active when it goes below zero.
 * draw_level_gauge_counter runs when gSecondGaugeMode is 1. Always returns 1.
 */
s32 update_second_level_gauge(s32 arg0) {
    LevelGaugeTimerState *gauge = &gLevelGaugeState;
    if (gauge->pendingValue != 0 || !(gauge->flags & 8)) {
        gauge->active = 1;
        gauge->pendingValue = 0;
        gauge->timer = 0xB4;
        if (gauge->flags & 8) goto count_down;
    } else {
count_down:
        gLevelGaugeState.timer = gLevelGaugeState.timer - 1;
        if (gLevelGaugeState.timer < 0) gLevelGaugeState.active = 0;
    }
    if (gSecondGaugeMode == 1) draw_level_gauge_counter(arg0);
    return 1;
}
