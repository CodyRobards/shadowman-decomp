/* machine draft (m2c) for gcc-2.7.2-kmc -G0 -mips3 -mgp32 -mfp32 -O2, tried by autopilot */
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

/** Converts a duration in microseconds to audio samples at the synth's
 * output rate: micros * outputRate * scale + offset (the two ROM float
 * constants at 0x102168/0x10216C), truncated to an integer and rounded
 * down to a multiple of 16 samples. libultra's _timeToSamples; used by
 * alSynSetVolume to turn the volume fade time into a sample count. */
s32 samples_for_duration(SamplesDurationSynth *synth, s32 micros) {
    return (s32) (((f32) micros * (f32) synth->outputRate * *(f32 *)0x102168) + *(f32 *)0x10216C) & ~0xF;
}
