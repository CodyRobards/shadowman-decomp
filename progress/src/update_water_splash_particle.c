typedef struct { f32 x, y, z; } ParticleVec3;
typedef struct {
    ParticleVec3 pos;      /* +0x00 */
    f32 size;              /* +0x0C */
    u8 pad_10[8];
    ParticleVec3 vel;      /* +0x18 */
    f32 rotationX;         /* +0x24 */
    f32 rotationY;         /* +0x28 */
    f32 rotationZ;         /* +0x2C */
    f32 spinX;             /* +0x30 */
    u8 pad_34[0x18];
    f32 scale;             /* +0x4C */
    f32 duration;          /* +0x50 */
    f32 life;              /* +0x54 */
} SplashParticle;
typedef struct { u8 pad_00[0x14]; f32 delta; } Globals802981B4;
extern Globals802981B4 gEffectState;
extern u8 D_80036D80[];
extern f32 gWaterLevel;
extern ParticleVec3 gParticleVelBase;
s32 random_next(void);
f32 random_scaled(f32);
SplashParticle *spawn_particle(SplashParticle *, s32, void *);

/**
 * Step one falling splash particle: move it by velocity * frame delta,
 * apply gravity to its downward velocity, and advance its rotation by its
 * (decaying) spin. If it drops below the water level, spawn a splash
 * particle at its position (random 70-109 life/duration, random size and
 * scale, base rotation vector) and end this particle (life = duration = 0).
 * The float constants at 0x215980..0x215990 are ROM-resident tuning values
 * (gravity, spin decay, size/scale ranges) in an overlay segment the
 * tooling does not load, so they stay as absolute-address reads.
 */
void update_water_splash_particle(SplashParticle *particle) {
    SplashParticle *splash;
    f32 scaleRange;

    particle->pos.x += particle->vel.x * gEffectState.delta;
    particle->pos.y += particle->vel.y * gEffectState.delta;
    particle->pos.z += particle->vel.z * gEffectState.delta;
    particle->vel.y -= gEffectState.delta * *(f32 *)0x215980;
    particle->rotationX += particle->spinX;
    particle->spinX *= *(f32 *)0x215984;
    if (particle->pos.y < gWaterLevel) {
        splash = spawn_particle(particle, 0, D_80036D80);
        if (splash != NULL) {
            splash->life = splash->duration = random_next() % 40 + 70;
            splash->size = random_scaled(*(f32 *)0x215988) + *(f32 *)0x21598C;
            *(ParticleVec3 *)&splash->rotationX = gParticleVelBase;
            scaleRange = *(f32 *)0x215990;
            splash->scale = random_scaled(scaleRange) + scaleRange;
        }
        particle->life = particle->duration = 0.0f;
    }
}
