typedef struct {
    s32 x;
    s32 y;
    s32 z;
} ParticleVec3;

typedef struct {
    ParticleVec3 pos;
    u8 padC[0x28 - 0xC];
    s32 field28;
    u8 pad2C[0x50 - 0x2C];
    f32 field50;
    f32 field54;
    u8 pad58[0x72 - 0x58];
    u8 flags72;
} TransitionParticle;

typedef struct {
    u8 pad0[0x21];
    u8 transitionParticleSpawned;
} EffectStateFlags;

typedef struct {
    u8 pad0[0x24];
    ParticleVec3 position;
} CameraPosSource;

extern EffectStateFlags gEffectState;
extern char D_80036D58[];
extern CameraPosSource gCamera;
TransitionParticle *spawn_particle(s32, s32, void *);
void allocate_particle_pool(s32);

/**
 * Spawns the single model-switch transition particle at the camera
 * position, unless the spawned flag in the effect state (+0x21) is
 * already set. If the particle pool is empty it is replenished with
 * one particle (allocate_particle_pool(1)) and the spawn retried.
 * The new particle has field28 cleared, field50/field54 set to the
 * constant at 0x215AC4, its position copied from the camera, and
 * flag bit 8 set in flags72. Returns the particle, or NULL if the
 * transition particle was already spawned.
 */
TransitionParticle *spawn_transition_particle(void) {
    TransitionParticle *particle = NULL;

    if (!gEffectState.transitionParticleSpawned) {
        gEffectState.transitionParticleSpawned = 1;
        particle = spawn_particle(0, 0, D_80036D58);
        if (particle == NULL) {
            allocate_particle_pool(1);
            particle = spawn_particle(0, 0, D_80036D58);
        }
        if (particle != NULL) {
            particle->field28 = 0;
            particle->field54 = particle->field50 = *(f32 *)0x215AC4;
            particle->pos = gCamera.position;
            particle->flags72 |= 8;
        }
    }
    return particle;
}
