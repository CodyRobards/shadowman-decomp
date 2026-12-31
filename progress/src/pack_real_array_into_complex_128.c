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
 * Packs 256 real input samples into 128 float pairs for a real-input FFT: pair i takes the i-th even
 * sample (sourceSamples[2i]) as its first component and the i-th odd sample counting down from the end
 * (sourceSamples[255-2i]) as its second. Destination and source are passed as addresses in s32, as in
 * the neighbouring multiply_complex_array_128.
 */
void pack_real_array_into_complex_128(s32 destPairs, s32 sourceSamples) {
    f32 *oddSample;
    f32 evenSample;
    s16 nextIndex;
    s16 i;
    s32 byteOffset;
    void *destEntry;

    i = 0;
    do {
        byteOffset = i * 8;
        destEntry = byteOffset + destPairs;
        oddSample = ((0xFF - (i * 2)) * 4) + sourceSamples;
        evenSample = *(f32 *)(byteOffset + sourceSamples);
        nextIndex = i + 1;
        i = nextIndex;
        M2C_FIELD(destEntry, f32 *, 0) = evenSample;
        M2C_FIELD(destEntry, f32 *, 4) = (f32) *oddSample;
    } while (nextIndex < 0x80);
}
