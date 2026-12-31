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
extern void *gFreeParticles;
extern void *gActiveParticles;
/**
 * Unlinks a pooled particle from the active particle list and pushes it onto the free list. The word
 * at +0x3C is the next link in both lists (active next, then free-list next after the push) and +0x40
 * is the back-pointer to the previous active particle (0 at the active head, whose removal updates
 * gActiveParticles); bit 2 of the flags byte at +0x72 is cleared as the particle is retired.
 */
void return_particle_to_free_list(void *particle) {
    void *prevParticle;
    void *nextParticle;
    prevParticle = M2C_FIELD(particle, void **, 0x40);
    M2C_FIELD(particle, u8 *, 0x72) &= 0xFB;
    if (prevParticle == 0) {
        gActiveParticles = M2C_FIELD(particle, void **, 0x3C);
        goto shared_tail;
    } else {
        M2C_FIELD(prevParticle, void **, 0x3C) = M2C_FIELD(particle, void **, 0x3C);
    }
shared_tail:
    nextParticle = M2C_FIELD(particle, void **, 0x3C);
    if (nextParticle != 0) {
        M2C_FIELD(nextParticle, void **, 0x40) = M2C_FIELD(particle, void **, 0x40);
    }
    nextParticle = gFreeParticles;
    gFreeParticles = particle;
    M2C_FIELD(particle, void **, 0x3C) = nextParticle;
}
