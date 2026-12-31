typedef struct {
    u8 pad00[0x2C];
    f32 lifeTotal;
    f32 lifeRemaining;
    u8 pad34[0x1C];
    u8 flags;
    u8 state;
    u8 pad52[2];
    EffectVec pos;
    EffectVec origin;
    EffectVec vel;
} RisingDebris;
typedef struct { EffectVec pos; u8 pad0C[0xC]; EffectVec vel; } RisingParticle;
typedef struct { EffectVec pos; u8 pad0C[0x48]; f32 timer; } RisingEmitter;
s32 random_next(void);
f32 random_offset(f32);
RisingParticle *spawn_capped_particle(void *, void *, f32, void *);
RisingDebris *try_spawn_capped_effect(void *, void *, s32, void *, s32);
extern s32 D_21782C;
extern s32 gParticleVelBase;
extern f32 gEffectFrameTimes[];
extern EffectVec D_2158D0;

/**
 * Per-frame update of a rising-debris emitter. Counts its timer down by the
 * frame delta (clamped at zero). On a random roll it spawns a debris effect
 * node jittered around the emitter position with a purely vertical velocity
 * and its origin reset to the global base vector plus jitter, then on a
 * second roll it spawns a particle at the emitter position that also rises
 * straight up.
 */
void update_rising_debris_emitter(RisingEmitter *emitter) {
    u8 scratch[0x10];
    f32 posJitter;
    f32 originJitter;
    f32 velY;
    RisingDebris *debris;
    RisingParticle *particle;


    emitter->timer -= gEffectFrameTimes[1];
    if (emitter->timer <= 0.0f) {
        emitter->timer = 0.0f;
    }
    if ((random_next() % 10) >= 7) {
        debris = try_spawn_capped_effect(emitter, &gParticleVelBase, 0, &D_21782C, 0);
        if (debris != NULL) {
            posJitter = *(f32 *)0x216158;
            velY = *(f32 *)0x21615C;
            debris->state = 0;
            debris->vel.z = 0.0f;
            debris->vel.x = 0.0f;
            debris->vel.y = velY;
            debris->pos.x += random_offset(posJitter);
            originJitter = *(f32 *)0x216160;
            debris->pos.z += random_offset(posJitter);
            debris->flags |= 4;
            debris->origin.x = D_2158D0.x + random_offset(originJitter);
            velY = random_offset(originJitter);
            debris->origin.y = D_2158D0.y;
            debris->origin.z = D_2158D0.z + velY;
            debris->lifeRemaining = debris->lifeTotal = *(f32 *)0x216164;
        }
        if ((random_next() % 10) >= 5) {
            posJitter = *(f32 *)0x216168;
            particle = spawn_capped_particle(&gParticleVelBase, &gParticleVelBase, posJitter, scratch);
            if (particle != NULL) {
                particle->pos.x = emitter->pos.x + random_offset(posJitter);
                particle->pos.z = emitter->pos.z + random_offset(posJitter);
                particle->pos.y = emitter->pos.y;
                particle->vel.z = 0.0f;
                particle->vel.x = 0.0f;
                particle->vel.y = *(f32 *)0x21616C;
            }
        }
    }
}
