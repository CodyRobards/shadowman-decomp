#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (((struct { __typeof__(*(type_ptr)0) v; } *)((s8 *)(expr) + (offset)))->v)
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

extern u16 D_8005EA0E;
extern void *gActiveParticles;
extern void *gFreeParticles;

typedef struct { s32 w[3]; } __repair_words3;
/**
 * Allocate a particle by popping the head of the free list (gFreeParticles), returning NULL when the
 * pool is empty. Copies the position triple (when given) to +0x00 and the velocity triple (when given)
 * to +0x18, zero-initializes state/timers/color, sets scale/duration/life to 0 and frame to -1, stores
 * the template-data word and the current sound-group u16, then links the particle at the head of the
 * active list (gActiveParticles). Callers (droplet, ambient, splash spawners) fill in size, lifetime
 * and rotation afterwards.
 */
void *spawn_particle(void *position, void *velocity, s32 templateData) {
    void *particle;

    particle = gFreeParticles;
    if (particle != NULL) {
        if (position != NULL) {
            M2C_FIELD(particle, __repair_words3 *, 0) = *(__repair_words3 *)position;
        }
        if (velocity != NULL) {
            M2C_FIELD(particle, __repair_words3 *, 0x18) = *(__repair_words3 *) ((s8 *) velocity + 0x0);
        }
        {
            f32 fzero = 0.0f;
            f32 fval = -1.0f;
            M2C_FIELD(particle, s8 *, 0x72) = 0;
            M2C_FIELD(particle, s8 *, 0x73) = 0;
            M2C_FIELD(particle, s8 *, 0x6A) = 0;
            M2C_FIELD(particle, s8 *, 0x69) = 0;
            M2C_FIELD(particle, s8 *, 0x68) = 0;
            M2C_FIELD(particle, s32 *, 0x48) = templateData;
            M2C_FIELD(particle, s32 *, 0x44) = 0;
            M2C_FIELD(particle, s32 *, 0x64) = 0;
            M2C_FIELD(particle, f32 *, 0x4C) = fzero;
            M2C_FIELD(particle, f32 *, 0x54) = fzero;
            M2C_FIELD(particle, f32 *, 0x50) = fzero;
            M2C_FIELD(particle, f32 *, 0x58) = fval;
        }
        M2C_FIELD(particle, u16 *, 0x70) = (u16) D_8005EA0E;
        gFreeParticles = M2C_FIELD(particle, void **, 0x3C);
        M2C_FIELD(particle, void **, 0x3C) = (void *) gActiveParticles;
        if (gActiveParticles != NULL) {
            M2C_FIELD(gActiveParticles, void **, 0x40) = particle;
        }
        M2C_FIELD(particle, s32 *, 0x40) = 0;
        gActiveParticles = particle;
    }
    return particle;
}
