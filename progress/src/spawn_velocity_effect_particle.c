typedef struct { s32 w[3]; } ParticleWords3;
typedef struct {
    u8 pad0[0xC];
    f32 valueC;
    s32 word10;
    u8 pad14[4];
    ParticleWords3 velocity;
    u8 pad24[0x2C];
    f32 value50;
    f32 value54;
    u8 pad58[4];
    f32 value5C;
    u8 pad60[0x13];
    s8 byte73;
} SpawnVelocityParticle;

f32 random_scaled(f32);
SpawnVelocityParticle *spawn_particle(void *, void *, void *);
extern char D_80036CE8[];

/**
 * Spawns a particle at position with no initial velocity from spawn_particle
 * (template D_80036CE8) and, if one was allocated, fills it in for the
 * directional effect particles used by create_effect (kinds 8/9/10):
 * copies the caller's direction triple to +0x18, stores the two caller
 * floats at +0x5C and +0xC, clears +0x10 and byte +0x73, stores the ROM
 * float constant at 0x215EC0 to +0x50, and computes +0x54 as
 * (limit - value5C) * (random_scaled(ROM float at 0x215EC4) + limit),
 * where limit is the ROM float at 0x215EC8. Returns the particle, or NULL
 * when the particle pool was empty. The three ROM float constants live in
 * an unmapped part of the ROM, so they are read by absolute address.
 */
SpawnVelocityParticle *spawn_velocity_effect_particle(void *position, ParticleWords3 *velocityDir, f32 value5CArg, f32 valueCArg) {
    SpawnVelocityParticle *particle = (SpawnVelocityParticle *)spawn_particle(position, NULL, D_80036CE8);
    if (particle != NULL) {
        f32 randomScale, initialValue, limitValue, computedValue;
        particle->velocity = *velocityDir;
        particle->value5C = value5CArg;
        particle->value50 = *(f32 *)0x215EC0;
        randomScale = random_scaled(*(f32 *)0x215EC4);
        initialValue = particle->value5C;
        limitValue = *(f32 *)0x215EC8;
        computedValue = (limitValue - initialValue) * (randomScale + limitValue);
        particle->byte73 = 0;
        particle->valueC = valueCArg;
        particle->word10 = 0;
        particle->value54 = computedValue;
    }
    return particle;
}
