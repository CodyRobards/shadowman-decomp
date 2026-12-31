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

extern M2C_UNK gSineOnOffState;

/**
 * Decrements the sine on/off countdown timer at gSineOnOffState+0x30 by one tick and returns 1 if the
 * timer was at or below zero before the decrement (expired), else 0. The lhu/shift/slti sequence is
 * the signed <=0 test on that s16 timer; called indirectly through a table like the other sine on/off
 * helpers.
 */
s32 decrement_sine_timer_and_report_expired(void) {
    M2C_UNK *state;
    s32 timerExpired;

    state = &gSineOnOffState;
    timerExpired = (M2C_FIELD(state, u16 *, 0x30) << 0x10) < 1;
    M2C_FIELD(state, u16 *, 0x30) = (u16) (M2C_FIELD(state, u16 *, 0x30) - 1);
    return timerExpired;
}

