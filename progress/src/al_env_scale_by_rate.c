/* SDK pool floats at their ROM addresses in the not-yet-split data segment,
 * named by use: scale turning the reconstructed fixed-point rate into a float,
 * and the power accumulator's starting value. */
#define AL_ENV_RATE_FIXED_SCALE (*(f32 *)0x1022E8)
#define AL_ENV_POW_START (*(f32 *)0x1022EC)

/**
 * Libaudio envelope helper used by the envelope mixer (func_80111470) to decay cvolL/cvolR: rebuilds
 * the fixed-point rate from rateInt/rateFrac (the pair al_env_calc_rate returns), raises it to
 * sampleDelta>>3 by square-and-multiply, and returns value times that power; returns value unchanged
 * when sampleDelta>>3 is zero.
 */
f32 al_env_scale_by_rate(f32 value, s32 sampleDelta, s32 rateInt, s32 rateFrac) {
    f32 base;
    f32 result;
    s32 exponent;
    s32 step;

    exponent = sampleDelta >> 3;
    step = 0;
    if (exponent == 0) return value;
    base = ((f32) (rateInt << 0x10) + (f32) (rateFrac & 0xFFFF)) * AL_ENV_RATE_FIXED_SCALE;
    result = AL_ENV_POW_START;
    do {
        if (exponent & 1) result *= base;
        exponent >>= 1;
        step += 1;
        if (exponent == 0) break;
        base *= base;
    } while (step < 0x20);
    return value * result;
}
