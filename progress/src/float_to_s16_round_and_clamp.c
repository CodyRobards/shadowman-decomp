/**
 * Rounds a float to an integer and clamps it to the s16 range: non-negative values get the bias
 * constant at 0x102888 added and are capped at 0x10288C, negative values get the constant at 0x102890
 * subtracted and are floored at 0x102894, then the result is truncated to s16. The four constants are
 * unmapped ROM floats, so they stay as absolute addresses.
 */
s16 float_to_s16_round_and_clamp(f32 value) {
    f32 rounded;

    if (value >= 0.0f) {
        rounded = value + *(f32 *)0x102888;
        if (*(f32 *)0x10288C < rounded) {
            rounded = *(f32 *)0x10288C;
        }
    } else {
        rounded = value - *(f32 *)0x102890;
        if (rounded < *(f32 *)0x102894) {
            rounded = *(f32 *)0x102894;
        }
    }
    return (s16)(s32)rounded;
}
