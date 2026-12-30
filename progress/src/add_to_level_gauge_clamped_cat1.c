typedef struct { u8 pad[0x90]; s32 gaugeValue; } S;
typedef struct { s32 thresholds[3]; } V;
extern S gLevelGaugeState;
extern s32 gLevelGaugeChangedFlagCat1;
extern V gLevelGaugeThresholdsCat1;
s32 count_menu_entries(s32);

/**
 * Adds `gaugeDelta` to the category-1 level-gauge value word at
 * gLevelGaugeState+0x90, clamping the result to
 * [0, gLevelGaugeThresholdsCat1.thresholds[count_menu_entries(1)]].
 * Returns the change actually applied (the delta reduced by any clamping;
 * 0 when the gauge was already at the bound it pressed against), and sets
 * gLevelGaugeChangedFlagCat1 (gLevelGaugeState+0x64) to 1 when that
 * applied change is non-zero. The category-0 sibling is
 * add_to_level_gauge_clamped (word at +0x84, thresholds at 0x20E260).
 * Called indirectly (no direct callers in the ROM).
 */
s32 add_to_level_gauge_clamped_cat1(s32 gaugeDelta) {
    V thresholdsCopy;
    s32 newValue;
    s32 maxValue;
    thresholdsCopy = gLevelGaugeThresholdsCat1;
    newValue = gLevelGaugeState.gaugeValue + gaugeDelta;
    gLevelGaugeState.gaugeValue = newValue;
    if (newValue < 0) {
        gaugeDelta -= newValue;
        gLevelGaugeState.gaugeValue = 0;
    } else {
        maxValue = thresholdsCopy.thresholds[count_menu_entries(1)];
        if (maxValue < gLevelGaugeState.gaugeValue) {
            gaugeDelta -= gLevelGaugeState.gaugeValue - maxValue;
            gLevelGaugeState.gaugeValue = maxValue;
        }
    }
    if (gaugeDelta != 0) {
        gLevelGaugeChangedFlagCat1 = 1;
    }
    return gaugeDelta;
}
