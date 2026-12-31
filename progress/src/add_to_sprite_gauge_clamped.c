extern struct { char pad[0x6C]; int x; } gLevelGaugeState;
extern float gSpritePulseTimer;
extern int D_80075AE8;

/**
 * Adds a non-negative amount to the sprite gauge at gLevelGaugeState+0x6C (negative amounts become 0),
 * restarts gSpritePulseTimer, and clamps the gauge at 10000. Returns the leftover that did not fit,
 * setting D_80075AE8 when there is any.
 */
int add_to_sprite_gauge_clamped(int amount) {
    if (amount < 0) {
        amount = 0;
    } else {
        int newGaugeValue = gLevelGaugeState.x + amount;
        gLevelGaugeState.x = newGaugeValue;
        gSpritePulseTimer = *(f32 *)0x20E254;
        if (newGaugeValue > 10000) {
            amount -= newGaugeValue - 10000;
            gLevelGaugeState.x = 10000;
        }
    }
    if (amount != 0) {
        D_80075AE8 = 1;
    }
    return amount;
}
