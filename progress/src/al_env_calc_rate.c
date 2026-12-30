/* 8-entry log table at 0x102238, indexed by mantissa (see below). */
typedef struct { f64 v[8]; } LogTable;
extern LogTable D_00102238;
/* SDK constants in the not-yet-split data segment, read at their ROM
 * addresses; named by use, values not asserted:
 *   0x102278 K_RATE   scale for 1/numSamples
 *   0x102280 K280     volume floor (clamps target, and silent current)
 *   0x102288 K288     at/below this, current volume counts as silent
 *   0x102290 K290     scale turning 1/numSamples into the pow exponent
 *   0x102298 K298     frexp zero test
 *   0x1022A0 K2A0 / 0x1022B0 K2B0  frexp upper/lower range bounds
 *   0x1022A8 K2A8     frexp shrink factor
 *   0x1022B8 K2B8     frexp sign test
 *   0x1022C0 K2C0     mantissa-to-log-table-index scale
 *   0x1022C8 K2C8 / 0x1022D0 K2D0  log-result scale and divisor
 *   0x1022D8 K2D8     log offset; also the pow accumulator's start value
 *   0x1022E0 K2E0     scale for the fractional part of the rate */
#define K_RATE (*(f32 *)0x102278)
#define K280 (*(f64 *)0x102280)
#define K288 (*(f64 *)0x102288)
#define K290 (*(f64 *)0x102290)
#define K298 (*(f64 *)0x102298)
#define K2A0 (*(f64 *)0x1022A0)
#define K2A8 (*(f64 *)0x1022A8)
#define K2B0 (*(f64 *)0x1022B0)
#define K2B8 (*(f64 *)0x1022B8)
#define K2C0 (*(f64 *)0x1022C0)
#define K2C8 (*(f64 *)0x1022C8)
#define K2D0 (*(f64 *)0x1022D0)
#define K2D8 (*(f64 *)0x1022D8)
#define K2E0 (*(f64 *)0x1022E0)

/* frexp() inlined: splits x into mantissa (returned, magnitude scaled
 * into the K2B0..K2A0 range) and exponent *exp, keeping the sign. */
static inline f64 frexp_inl(f64 x, s32 *exp) {
    f64 magnitude;
    *exp = 0;
    if (x == K298) return x;
    magnitude = __builtin_fabs(x);
    {
        f64 upper = K2A0;
        if (magnitude >= upper) {
            f64 shrink = K2A8;
            do {
                magnitude *= shrink;
                (*exp)++;
            } while (magnitude >= upper);
        }
    }
    {
        f64 lower = K2B0;
        while (magnitude < lower) {
            magnitude += magnitude;
            (*exp)--;
        }
    }
    return (x > K2B8) ? magnitude : -magnitude;
}

/**
 * Libaudio helper for al_env_mixer_filter(): computes the exponential
 * envelope rate that carries a volume from curVol to tgtVol over
 * numSamples samples, approximating (tgtVol/curVol)^(1/numSamples) by
 * frexp() decomposition, a log-table lookup and powering by squaring
 * (then cubed by squaring thrice). The fixed-point rate is split: the
 * integer part is returned (the caller's rate-main half) and the
 * fractional part is stored through rateFrac (the rate-low half).
 * With numSamples == 0) the rate is maximum (0x7FFF, 0xFFFF) when the
 * volume must rise or hold, and zero when it must fall. Target is
 * clamped to the volume floor, and a silent current volume is treated
 * as the floor so the ratio stays finite.
 */
s16 al_env_calc_rate(f64 curVol, f64 tgtVol, s32 numSamples, u16 *rateFrac) {
    f64 invSamples = K_RATE / (f32)numSamples;
    f64 rate;
    s16 rateInt;
    if (numSamples == 0) {
        if (curVol <= tgtVol) {
            *rateFrac = 0xFFFF;
            return 0x7FFF;
        }
        *rateFrac = 0;
        return 0;
    }
    if (tgtVol < K280) tgtVol = K280;
    if (curVol <= K288) curVol = K280;
    {
        LogTable logTable = D_00102238;
        s32 exponent = (s32)(invSamples * K290);
        s32 exp;
        f64 mantissa = frexp_inl(tgtVol / curVol, &exp);
        s32 tableIndex = (s32)(mantissa * K2C0) - 8;
        f64 base = (logTable.v[tableIndex] + (f64)exp) * K2C8 / K2D0 + K2D8;
        rate = K2D8;
        while (exponent != 0) {
            if (exponent & 1) rate *= base;
            base *= base;
            exponent >>= 1;
        }
    }
    rate *= rate;
    rate *= rate;
    rate *= rate;
    rateInt = (s32)rate;
    *rateFrac = (s32)((rate - (f64)(f32)rateInt) * K2E0);
    return rateInt;
}
