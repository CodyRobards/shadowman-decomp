extern int gParticleVelBase;
extern int D_80036B20;
extern int D_80036B24;
extern char D_80036D80[];
u32 random_next(void);
f32 random_scaled(f32);
void *spawn_particle(s32, int *, char *);

typedef struct { s32 a; s32 b; s32 c; } Words3;

typedef struct {
    u8 pad_00[0x0C];
    f32 size;
    u8 pad_10[0x24 - 0x10];
    Words3 rotation;
    u8 pad_30[0x4C - 0x30];
    f32 scale;
    f32 duration;
    f32 life;
    u8 pad_58[0x10];
    s32 unk_68;
    s32 unk_6C;
} S_func_80297AF4_result;

/**
 * Spawn a droplet particle at the given position triple (passed through to
 * spawn_particle as its first argument): allocates a particle via
 * spawn_particle with the shared velocity base and the droplet template at
 * D_80036D80, then randomizes its lifetime (70...109 frames, set as both
 * duration and life), scale and size from the ROM float constants, and copies
 * the velocity-base triple into its rotation. Returns the particle, or NULL
 * if none was allocated. Callers (water/gravity effects) drop the result.
 */
void *spawn_droplet_particle(s32 position) {
    s32 randomValue;
    f32 scaleBase;
    f32 lifetime;
    S_func_80297AF4_result *particle;

    particle = spawn_particle(position, &gParticleVelBase, D_80036D80);
    if (particle != NULL) {
        randomValue = random_next();
        scaleBase = *(f32 *)0x215934;
        lifetime = (f32)((randomValue % 40) + 0x46);
        particle->duration = lifetime;
        particle->life = lifetime;
        particle->scale = random_scaled(scaleBase) + scaleBase;
        particle->size = random_scaled(*(f32 *)0x215938) + *(f32 *)0x21593C;
        particle->rotation = *(Words3 *)&gParticleVelBase;
    }
    return particle;
}
