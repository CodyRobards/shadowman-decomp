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

/**
 * Empty no-op stub: the body is just jr ra. Directly called from 13 places across transition, camera,
 * effects and weapon code, each passing a small integer (0, 1 or 4) in $a0 that it ignores, and every
 * caller drops the result — a placeholder hook for a subsystem that does nothing in this build.
 */
void noop_hook(void) {

}

