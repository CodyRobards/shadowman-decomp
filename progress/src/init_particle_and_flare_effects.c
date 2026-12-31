typedef struct ParticleNode {
    u8 pad00[0x3C];
    struct ParticleNode *next;
    u8 pad40[0x34];
} ParticleNode;
typedef struct { u8 r, g, b, a; } EffectColor;
typedef struct { s32 first; s32 second; } EmitterSoundState;
void *mem_block_alloc_zeroed(s32 size, s32 arg1, s32 arg2);
void init_trail_set(void);
extern s8 gEmitterSoundActive;
extern s32 gCameraParticleEffect;
extern s32 gSecondCameraParticleEffect;
extern EmitterSoundState gEmitterSounds;
extern EffectColor gParticleColorRed;
extern EffectColor gParticleColorGrey;
extern s32 gAmbientFx;
extern EffectColor D_8007BAD8;
extern s32 gCappedParticleCount;
extern s32 gCollectParticle;
extern s32 gActiveParticles;
extern void *gFlareEntries;
extern EffectColor gEffectColors[];
extern ParticleNode *D_8007BB1C;
extern s32 gFlareCount;
extern ParticleNode *gFreeParticles;
extern u8 gOneShotEffectFlags[];

/**
 * Initializes the particle/flare effects. Allocates the flare entries and
 * a particle pool, links the pool into a free list (head kept in both
 * D_8007BB1C and gFreeParticles, last node's next is NULL), clears 22 bytes
 * at gOneShotEffectFlags and the emitter-sound/ambient-fx state, then sets the
 * preset particle colors: grey, translucent white (alpha 0x80), dark red,
 * and four fully white effect colors.
 */
void init_particle_and_flare_effects(void) {
    ParticleNode *particlePool;
    s32 i;
    u8 *clearCursor;

    init_trail_set();
    gCappedParticleCount = 0;
    gFlareCount = 0;
    gFlareEntries = mem_block_alloc_zeroed(0x708, 2, 0);
    particlePool = mem_block_alloc_zeroed(0xB540, 2, 0);
    D_8007BB1C = particlePool;
    gFreeParticles = particlePool;
    gActiveParticles = 0;
    for (i = 0; i < 399; i++) {
        particlePool[i].next = &particlePool[i + 1];
    }
    D_8007BB1C[i].next = 0;
    i = 21;
    clearCursor = &gOneShotEffectFlags[i];
    do {
        *clearCursor = 0;
        i--;
        clearCursor--;
    } while (i >= 0);
    gCameraParticleEffect = 0;
    gSecondCameraParticleEffect = 0;
    gAmbientFx = 0;
    gEmitterSounds.second = 0;
    gEmitterSoundActive = 0;
    gEmitterSounds.first = 0;
    gCollectParticle = 0;
    gParticleColorGrey.b = 0x9D;
    gParticleColorGrey.r = 0x9D;
    gParticleColorGrey.g = 0x9D;
    gParticleColorGrey.a = 0xFF;
    D_8007BAD8.r = D_8007BAD8.g = D_8007BAD8.b = 0xFF;
    D_8007BAD8.a = 0x80;
    gParticleColorRed.r = 0x64;
    gParticleColorRed.g = 0;
    gParticleColorRed.b = 0;
    for (i = 0; i < 4; i++) {
        gEffectColors[i].a = 0xFF;
        gEffectColors[i].b = 0xFF;
        gEffectColors[i].r = 0xFF;
        gEffectColors[i].g = 0xFF;
    }
}
