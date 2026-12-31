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

/** Scales a synth-frame value by the synth's output rate and a ROM float
 * scale, plus a ROM float offset, truncated to an integer sample count.
 * run_synth_frame adds the result to the next client's samplesLeft. */
s32 synth_scale_samples(SamplesDurationSynth *synth, s32 value) {
    return (s32) (((f32) value * (f32) synth->outputRate * *(f32 *)0x102170) + *(f32 *)0x102174);
}
