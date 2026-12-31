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

extern M2C_UNK gFrameCounters;

/**
 * Ticks a timed actor state's countdown (word at +0x34) down by the frame-tick delta at
 * gFrameCounters+4. When it drops below zero it reloads from the duration word at +0x30 and returns 1
 * (expired); otherwise it returns 0. Reloading keeps the timer periodic for the timed actor behaviours
 * that call this.
 */
s32 tick_countdown_timer(void *state) {
    s32 remaining;
    s32 expired;

    expired = 0;
    remaining = M2C_FIELD(state, s32 *, 0x34) - M2C_FIELD(&gFrameCounters, s32 *, 4);
    M2C_FIELD(state, s32 *, 0x34) = remaining;
    if (remaining < 0) {
        expired = 1;
        M2C_FIELD(state, s32 *, 0x34) = (s32) M2C_FIELD(state, s32 *, 0x30);
    }
    return expired;
}

