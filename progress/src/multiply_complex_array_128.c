/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */
#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

/**
 * Multiplies 128 complex values in place by per-index complex factors: values holds 128 (real, imag)
 * float pairs (8-byte stride), realFactors/imagFactors hold the matching factor components (4-byte
 * stride). Each entry becomes (real*factorReal - imag*factorImag, real*factorImag + imag*factorReal).
 */
void multiply_complex_array_128(s32 values, s32 realFactors, s32 imagFactors) {
    f32 realTimesFactorReal;
    f32 factorReal;
    f32 factorImag;
    f32 imag;
    f32 imagTimesFactorReal;
    f32 real;
    f32 realTimesFactorImag;
    f32 imagTimesFactorImag;
    s16 nextIndex;
    s16 i;
    s32 floatOffset;
    void *entry;

    i = 0;
    do {
        entry = (i * 8) + values;
        floatOffset = i * 4;
        real = M2C_FIELD(entry, f32 *, 0);
        factorReal = *(f32 *)(floatOffset + realFactors);
        realTimesFactorReal = real * factorReal;
        imag = M2C_FIELD(entry, f32 *, 4);
        factorImag = *(f32 *)(floatOffset + imagFactors);
        imagTimesFactorImag = imag * factorImag;
        realTimesFactorImag = real * factorImag;
        imagTimesFactorReal = imag * factorReal;
        nextIndex = i + 1;
        i = nextIndex;
        M2C_FIELD(entry, f32 *, 0) = (f32) (realTimesFactorReal - imagTimesFactorImag);
        M2C_FIELD(entry, f32 *, 4) = (f32) (realTimesFactorImag + imagTimesFactorReal);
    } while (nextIndex < 0x80);
}

