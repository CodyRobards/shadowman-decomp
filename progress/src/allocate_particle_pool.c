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

void *mem_block_alloc_zeroed(s32, M2C_UNK, M2C_UNK);         /* extern */
extern void *gFreeParticles;

typedef struct Particle Particle;
struct Particle {
    u8 pad00[0x3C];
    Particle *nextParticle;
    u8 pad40[0x74 - 0x40];
};

/**
 * Allocates count zeroed 0x74-byte particles and links them into the free
 * list headed by gFreeParticles: each particle's nextParticle (+0x3C)
 * points to the following particle, and the last one's is NULL. Spawners
 * call this with 1 when the free pool runs dry and retry the spawn.
 */
void allocate_particle_pool(s32 count) {
    s32 nextOffset;
    u32 linkCount;
    u32 index;
    Particle *baseParticle;
    Particle *particle;

    particle = mem_block_alloc_zeroed(count * 0x74, 2, 0);
    gFreeParticles = particle;
    if (count != 1) {
        linkCount = count - 1;
        index = 0;
        if (linkCount != 0) {
            nextOffset = 0x74;
            baseParticle = particle;
            do {
                particle->nextParticle = (Particle *)((s8 *)baseParticle + nextOffset);
                nextOffset += 0x74;
                index += 1;
                particle++;
            } while (index < linkCount);
        }
        ((Particle *)gFreeParticles)[index].nextParticle = NULL;
        return;
    }
    particle->nextParticle = NULL;
}
