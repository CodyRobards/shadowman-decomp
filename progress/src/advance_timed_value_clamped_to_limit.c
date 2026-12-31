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

extern f32 gEffectDelta;

/* A timed value advanced once per frame: value (+0x58) moves by
 * rate (+0x5C) * the effect frame delta, up to a limit; reaching the
 * limit clears flag54 (+0x54). Only these fields are touched here. */
typedef struct {
    u8 pad00[0x54];
    s32 flag54;
    f32 value;
    f32 rate;
} TimedValue;

/**
 * Advance timedValue->value by timedValue->rate * gEffectDelta (the
 * effect frame delta). If the result passes limit, clamp value to
 * (f32)limit and clear flag54. Called through a function table (no
 * direct callers in the ROM).
 */
void advance_timed_value_clamped_to_limit(TimedValue *timedValue, s32 limit) {
    f32 newValue;
    f32 limitFloat;

    newValue = timedValue->value + (timedValue->rate * gEffectDelta);
    limitFloat = (f32)limit;
    timedValue->value = newValue;
    if (limitFloat < newValue) {
        timedValue->value = limitFloat;
        timedValue->flag54 = 0;
    }
}
