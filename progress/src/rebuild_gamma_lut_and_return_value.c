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

M2C_UNK build_gamma_lut();                            /* extern */

/**
 * Rebuilds the gamma lookup table via build_gamma_lut() and returns its float argument unchanged. No
 * direct callers were found, so it is presumably reached through a pointer or table in the
 * menu/settings code that sits around it.
 */
f32 rebuild_gamma_lut_and_return_value(f32 value) {
    build_gamma_lut();
    return value;
}

