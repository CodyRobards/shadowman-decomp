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

M2C_UNK free_effect_emitter_if_expired();                            /* extern */

/* Effect emitter record (see spawn_effect_emitter): the duration at
 * +0x50 (started at 100.0) and the life timer at +0x54 counted down by
 * update_effect_emitter. */
typedef struct {
    u8 pad00[0x50];
    f32 duration;
    f32 life;
} TimerExpiringEmitter;

/**
 * Retire an effect emitter once its life timer has run out: if the
 * timer at +0x54 is <= 0, hand the emitter to
 * free_effect_emitter_if_expired, which re-checks both timers, frees
 * the block the emitter owns and returns it to the particle free list.
 * The emitter is still in $a0 at the call, as the unprototyped callee
 * declaration expects.
 */
void retire_effect_emitter_on_timer_expiry(TimerExpiringEmitter *emitter) {
    if (emitter->life <= 0.0f) {
        free_effect_emitter_if_expired();
    }
}
