extern struct { char pad[0x78]; int gaugeValue; } gLevelGaugeState;
extern int gLevelGaugeStateChangedFlag;

/**
 * Adds delta to the level gauge's upper value (the word at +0x78 of the
 * gauge state, on the 0..10000 scale drawn by draw_level_gauge_value_spans),
 * clamping it to [0, 10000]. Returns the leftover part of delta that did
 * not fit after clamping, and sets gLevelGaugeStateChangedFlag when any
 * leftover remains.
 */
int apply_level_gauge_delta(int delta) {
    int newValue = gLevelGaugeState.gaugeValue + delta;
    gLevelGaugeState.gaugeValue = newValue;
    if (newValue < 0) {
        delta -= newValue;
        gLevelGaugeState.gaugeValue = 0;
    } else if (newValue > 10000) {
        delta = (10000 - newValue) + delta;
        gLevelGaugeState.gaugeValue = 10000;
    }
    if (delta != 0) {
        gLevelGaugeStateChangedFlag = 1;
    }
    return delta;
}
