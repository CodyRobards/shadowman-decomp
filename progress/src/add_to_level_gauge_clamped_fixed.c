typedef struct { u8 pad[0x8C]; s32 gaugeValue; } S;
extern S gLevelGaugeState;
extern s32 gLevelGaugeChangedFlagFixed;

/**
 * Adds `gaugeDelta` to the level-gauge value word at
 * gLevelGaugeState+0x8C, clamping the result to the fixed range
 * [0, 0x200]. Returns the change actually applied (the delta reduced
 * by any clamping; 0 when the gauge was already at the bound it
 * pressed against), and sets gLevelGaugeChangedFlagFixed
 * (gLevelGaugeState+0x60) to 1 when that applied change is non-zero.
 * Fixed-max sibling of add_to_level_gauge_clamped /
 * add_to_level_gauge_clamped_cat1, which clamp to a per-category
 * thresholds table. Called indirectly (no direct callers in the ROM).
 */
s32 add_to_level_gauge_clamped_fixed(s32 gaugeDelta) {
    s32 newValue = gLevelGaugeState.gaugeValue + gaugeDelta;
    gLevelGaugeState.gaugeValue = newValue;
    if (newValue < 0) {
        gaugeDelta -= newValue;
        gLevelGaugeState.gaugeValue = 0;
    } else if (newValue > 0x200) {
        gaugeDelta -= newValue - 0x200;
        gLevelGaugeState.gaugeValue = 0x200;
    }
    if (gaugeDelta != 0) {
        gLevelGaugeChangedFlagFixed = 1;
    }
    return gaugeDelta;
}
