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

/* Effect emitter record (see spawn_effect_emitter): the float at +0x50
 * (started at 100.0) and the timer at +0x54 counted down by
 * update_effect_emitter. */
typedef struct {
    u8 pad00[0x50];
    f32 field50;
    f32 timer;
} ExpiringEffectEmitter;

/* gEffectState bytes cleared on expiry: two per-slot active flags at
 * +0x20/+0x21. */
typedef struct {
    u8 pad00[0x20];
    s8 flag20;
    s8 flag21;
} EffectExpiryState;

extern EffectExpiryState gEffectState;

/**
 * Retire an effect emitter whose timer (+0x54) has run out: clear the
 * two gEffectState slot flags at +0x20/+0x21, zero both emitter timers
 * (+0x50/+0x54) so the expiry check in free_effect_emitter_if_expired
 * passes, and hand the emitter to it to release its block and return
 * it to the free list.
 */
void retire_expired_effect_emitter(ExpiringEffectEmitter *emitter) {
    if (emitter->timer <= 0.0f) {
        gEffectState.flag20 = 0;
        gEffectState.flag21 = 0;
        emitter->field50 = 0.0f;
        emitter->timer = 0.0f;
        free_effect_emitter_if_expired();
    }
}
