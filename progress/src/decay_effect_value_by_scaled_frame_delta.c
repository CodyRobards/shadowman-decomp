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

extern M2C_UNK gEffectFrameTimes;

/**
 * Decays the effect's float at +0x70 (decayingValue, as in sibling
 * tick_effect_decay_when_class_flag_set) by scale times the frame delta (gEffectFrameTimes+4, i.e.
 * gEffectDelta). Called through a table with no direct callers known.
 */
void decay_effect_value_by_scaled_frame_delta(void *effect, f32 scale) {
    M2C_FIELD(effect, f32 *, 0x70) = (f32) (M2C_FIELD(effect, f32 *, 0x70) - (scale * M2C_FIELD(&gEffectFrameTimes, f32 *, 4)));
}

