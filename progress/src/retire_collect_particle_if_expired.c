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

/* Pooled particle spawned by spawn_particle and tracked in
 * gCollectParticle by trigger_collect_entry_effect: ownedBlock at
 * +0x44 is freed by free_effect_emitter_if_expired, duration (+0x50)
 * and life (+0x54) are both set from the collect lifespan constant,
 * and life counting down to <= 0 marks the particle expired. */
typedef struct CollectParticle {
    u8 pad00[0x44];
    s32 ownedBlock;
    u8 pad48[8];
    f32 duration;
    f32 life;
    u8 pad58[0x18];
    s16 level;
    u8 kind;
    s8 state;
} CollectParticle;

void free_effect_emitter_if_expired(CollectParticle *);
extern void *gCollectParticle;

/**
 * Retire the spirit-collect particle once its life expires: if
 * gCollectParticle is still set and the particle's life timer has
 * run down, detach its owned block, hand the particle to
 * free_effect_emitter_if_expired (which returns it to the free list
 * without freeing the detached block), and clear gCollectParticle.
 * The caller forces expiry by zeroing the life timer.
 */
void retire_collect_particle_if_expired(CollectParticle *particle) {
    if ((gCollectParticle != NULL) && (particle->life <= 0.0f)) {
        particle->ownedBlock = 0;
        free_effect_emitter_if_expired(particle);
        gCollectParticle = NULL;
    }
}
