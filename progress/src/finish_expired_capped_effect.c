/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */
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

/* Capped effect (see try_spawn_capped_effect) at expiry: lifeTotal at
 * +0x2C and lifeRemaining at +0x30 (the same pair finish_expired_effect
 * gates on), plus the heap block at +0xC freed here. */
typedef struct {
    char pad00[0xC];
    void *memBlock;
    char pad10[0x1C];
    f32 lifeTotal;
    f32 lifeRemaining;
} CappedEffectExpiry;

void mem_block_free(void *);
void finish_expired_effect(CappedEffectExpiry *);
extern s32 gCappedEffectCount;

/**
 * Finishes a capped effect whose life has run out (lifeRemaining <= 0
 * with a non-negative lifeTotal, the same gate finish_expired_effect
 * uses): frees its heap block at +0xC if it has one, decrements the
 * active capped-effect count so a new one may spawn, then hands off to
 * finish_expired_effect for the sound/stop handling. Called through a
 * table (no direct callers).
 */
void finish_expired_capped_effect(CappedEffectExpiry *effect) {
    void *memBlock;

    if ((effect->lifeRemaining <= 0.0f) && (effect->lifeTotal >= 0.0f)) {
        memBlock = effect->memBlock;
        if (memBlock != NULL) {
            mem_block_free(memBlock);
        }
        gCappedEffectCount -= 1;
        finish_expired_effect(effect);
    }
}
