extern struct { char pad[0x88]; int value; } gLevelGaugeState;
extern int D_80075B04;
/**
 * Adds amount to the level gauge value in gLevelGaugeState, clamping the
 * result to 0..999. Returns the part of amount that could not be applied
 * because of the clamp (negative when the value underflowed, positive
 * when it overflowed), and sets D_80075B04 to 1 whenever any remainder
 * is left over.
 */
int adjust_level_gauge_value(int amount) {
    int newValue = gLevelGaugeState.value + amount;
    gLevelGaugeState.value = newValue;
    if (newValue < 0) {
        amount -= newValue;
        gLevelGaugeState.value = 0;
    } else if (newValue >= 1000) {
        amount -= newValue - 999;
        gLevelGaugeState.value = 999;
    }
    if (amount != 0) {
        D_80075B04 = 1;
    }
    return amount;
}
