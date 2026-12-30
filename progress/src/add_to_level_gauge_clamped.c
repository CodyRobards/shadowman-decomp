typedef struct { u8 pad[0x84]; s32 gaugeValue; } S;
typedef struct { s32 thresholds[3]; } V;
extern S gLevelGaugeState;
extern s32 gLevelGaugeChangedFlag;
extern V gLevelGaugeThresholds;
s32 count_menu_entries(s32);

/**
 * Adds `gaugeDelta` to the level-gauge value word at gLevelGaugeState+0x84,
 * clamping the result to [0, gLevelGaugeThresholds.thresholds[count_menu_entries(0)]].
 * Returns the change actually applied (the delta reduced by any clamping;
 * 0 when the gauge was already at the bound it pressed against), and sets
 * gLevelGaugeChangedFlag (gLevelGaugeState+0x58) to 1 when that applied
 * change is non-zero. Called indirectly (no direct callers in the ROM).
 */
s32 add_to_level_gauge_clamped(s32 gaugeDelta) {
    V thresholdsCopy;
    s32 newValue;
    s32 maxValue;
    thresholdsCopy = gLevelGaugeThresholds;
    newValue = gLevelGaugeState.gaugeValue + gaugeDelta;
    gLevelGaugeState.gaugeValue = newValue;
    if (newValue < 0) {
        gaugeDelta -= newValue;
        gLevelGaugeState.gaugeValue = 0;
    } else {
        maxValue = thresholdsCopy.thresholds[count_menu_entries(0)];
        if (maxValue < gLevelGaugeState.gaugeValue) {
            gaugeDelta -= gLevelGaugeState.gaugeValue - maxValue;
            gLevelGaugeState.gaugeValue = maxValue;
        }
    }
    if (gaugeDelta != 0) {
        gLevelGaugeChangedFlag = 1;
    }
    return gaugeDelta;
}
