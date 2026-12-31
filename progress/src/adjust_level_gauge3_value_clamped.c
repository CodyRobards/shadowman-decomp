typedef struct { char pad[0x78]; s32 maximum; s32 pad7C; s32 value; } S;
extern S gLevelGaugeState;
extern s16 gGauge3Red, gGauge3Green, gGauge3Blue;
extern f32 gSpritePulseTimer, D_80030F1C;
extern s32 D_80075AFC;

/**
 * Adds `gaugeDelta` to the level-gauge value word at
 * gLevelGaugeState+0x80, clamped to [0, gLevelGaugeState+0x78].
 * A positive delta flashes the gauge 3 colour to (255, 255, 0) --
 * the bright colour tick_gauge_colour_fade fades back to its resting
 * (0xC8, 0x77, 2) -- and resets both pulse timers to the ROM float at
 * 0x20E25C. Returns the leftover delta that clamping rejected
 * (0 when the whole delta applied), setting the flag word at
 * 0x80075AFC to 1 when the leftover is non-zero. Called indirectly
 * (no direct callers in the ROM), like add_to_level_gauge_clamped.
 */
s32 adjust_level_gauge3_value_clamped(s32 gaugeDelta) {
    S *state = &gLevelGaugeState;
    state->value += gaugeDelta;
    if (gaugeDelta > 0) {
        gGauge3Red = 0xFF;
        gGauge3Green = 0xFF;
        gGauge3Blue = 0;
        gSpritePulseTimer = *(f32 *)0x20E25C;
        D_80030F1C = *(f32 *)0x20E25C;
    }
    if (state->value < 0) {
        gaugeDelta -= state->value;
        state->value = 0;
    } else if (state->maximum < state->value) {
        gaugeDelta -= state->value - state->maximum;
        state->value = state->maximum;
    }
    if (gaugeDelta != 0) {
        D_80075AFC = 1;
    }
    return gaugeDelta;
}
