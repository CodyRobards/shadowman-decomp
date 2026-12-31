extern struct { char pad[0x74]; int x; } gLevelGaugeState;
extern int gGauge74ChangedFlag;
/**
 * Adds gaugeDelta to the gauge value word at gLevelGaugeState+0x74, clamped to [0, 10000]. Returns the
 * change actually applied (the delta reduced by any clamping), and sets gGauge74ChangedFlag to 1 when
 * that applied change is non-zero. Called indirectly (no direct callers), like its sibling
 * add_to_level_gauge_clamped.
 */
int add_to_gauge_value74_clamped(int gaugeDelta) {
    int newValue = gLevelGaugeState.x + gaugeDelta;
    gLevelGaugeState.x = newValue;
    if (newValue < 0) {
        gaugeDelta -= newValue;
        gLevelGaugeState.x = 0;
    } else if (newValue > 10000) {
        gaugeDelta = (10000 - newValue) + (gaugeDelta);
        gLevelGaugeState.x = 10000;
    }
    if (gaugeDelta != 0) {
        gGauge74ChangedFlag = 1;
    }
    return gaugeDelta;
}

