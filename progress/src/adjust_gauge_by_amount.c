extern u8 D_8007DB7F;
extern struct { char pad[0x6C]; s32 capacity; s32 currentAmount; } gLevelGaugeState;
extern s16 gGauge1Green;
extern f32 gSpritePulseTimer;
extern s32 D_80075AEC;

/**
 * Applies a delta to the level gauge's current amount, clamped to [0, capacity]: if the gauge is
 * locked (D_8007DB7F == 1) the delta is returned unchanged; an increase pulses the gauge green and
 * resets the sprite pulse timer, and hitting either limit caps the applied amount. Sets D_80075AEC
 * when the (possibly clamped) applied delta is nonzero, and returns that applied delta.
 */
s32 adjust_gauge_by_amount(s32 delta) {
    s32 newAmount;
    if (D_8007DB7F == 1) {
        return delta;
    }
    newAmount = gLevelGaugeState.currentAmount + delta;
    gLevelGaugeState.currentAmount = newAmount;
    if (newAmount <= 0) {
        delta -= newAmount;
        gLevelGaugeState.currentAmount = 0;
    } else {
        gGauge1Green = 0xFF;
        gSpritePulseTimer = *(f32 *)0x20E258;
        if (gLevelGaugeState.capacity < newAmount) {
            delta -= newAmount - gLevelGaugeState.capacity;
            gLevelGaugeState.currentAmount = gLevelGaugeState.capacity;
        }
    }
    if (delta != 0) {
        D_80075AEC = 1;
    }
    return delta;
}
