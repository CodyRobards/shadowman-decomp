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

/* Effect emitter record (a pooled effect particle): the duration at
 * +0x50 (started at 100.0 by spawn_effect_emitter) and the life/timer
 * at +0x54 that update_effect_emitter counts down. */
typedef struct {
    u8 pad00[0x50];
    f32 duration;
    f32 life;
} ForceExpireEmitter;

void free_effect_emitter_if_expired(ForceExpireEmitter *);       /* extern */

/**
 * Force-expires the effect emitter handed in by a script command
 * (execute_script_command passes the current emitter): once its life
 * timer at +0x54 has run to zero, its duration at +0x50 is also
 * zeroed so free_effect_emitter_if_expired's expiry check passes,
 * and the emitter is freed back to the particle pool.
 */
void force_expire_effect_emitter(ForceExpireEmitter *emitter) {
    if (emitter->life == 0.0f) {
        emitter->duration = 0.0f;
        free_effect_emitter_if_expired(emitter);
    }
}
