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
 * Table-dispatched script stub that does nothing and always returns 0. It sits in the small
 * predicate/action cluster between play_sound_1f_once and is_level9_lift_at_step5_flag40_clear; no
 * direct callers are known, so its exact script slot is unidentified, but as a predicate it reads as
 * always-false and as an action as immediately done.
 */
s32 script_stub_returning_zero(void) {
    u8 __repair_frame[16];
    return 0;
}

