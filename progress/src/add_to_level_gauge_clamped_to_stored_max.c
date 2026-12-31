extern struct { char pad[0x78]; s32 maximum; s32 value; } gLevelGaugeState;
extern s32 gGauge7CChangedFlag;

/**
 * Adds `delta` to the level-gauge value at gLevelGaugeState+0x7C,
 * clamped to [0, the stored maximum at +0x78]. Returns the delta
 * that clamping rejected (0 when the whole delta applied), and
 * sets gGauge7CChangedFlag to 1 when that leftover is non-zero.
 */
s32 add_to_level_gauge_clamped_to_stored_max(s32 delta) {
    s32 newValue;

    newValue = gLevelGaugeState.value + delta;
    gLevelGaugeState.value = newValue;
    if (newValue < 0) {
        delta -= newValue;
        gLevelGaugeState.value = 0;
    } else if (newValue > gLevelGaugeState.maximum) {
        delta -= newValue - gLevelGaugeState.maximum;
        gLevelGaugeState.value = gLevelGaugeState.maximum;
    }
    if (delta != 0) {
        gGauge7CChangedFlag = 1;
    }
    return delta;
}
