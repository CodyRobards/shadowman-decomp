f32 random_offset(f32);
f32 random_scaled(f32);
s32 spawn_particle_type47(f32 *, f32 *);
void *spawn_effect(s32, s32, s32, f32, f32, s32);
extern s32 gParticleVelBase;

typedef struct { unsigned char pad_0[84]; unsigned int field_54; unsigned int field_58; unsigned int field_5C; } __repair_record_arg0;
/**
 * Spawns an impact particle burst at the source record's position (+0x54): four type-0x46 effects at
 * randomly jittered positions, then 32 type-0x47 particles with random velocity offsets. Called from
 * effect contact handlers.
 */
void spawn_impact_particle_burst(void *source) {
    f32 sp18[3];
    struct VecWords { u32 w[3]; } sp28words;
    f32 randomValue;
    s32 effectIndex;
    s32 particleIndex;
    f32 positionJitter = *(f32 *)0x216AE0;
    f32 velocityXBase = *(f32 *)0x216AE4;
    f32 velocityYBase = *(f32 *)0x216AE8;
    f32 velocityY;

    for (effectIndex = 0U; effectIndex < 4U; effectIndex++) {
        sp28words = *(struct VecWords *)((s8 *)source + 0x54);
        { ((f32 *)sp28words.w)[0] += random_offset(positionJitter);
        ((f32 *)sp28words.w)[1] += random_offset(positionJitter);
        ((f32 *)sp28words.w)[2] += random_offset(positionJitter);
        randomValue = random_scaled(*(f32 *)0x216AEC) + velocityXBase;
        velocityY = random_scaled(*(f32 *)0x216AF0) + velocityYBase;
        spawn_effect(0x46, sp28words.w, &gParticleVelBase, randomValue, velocityY, 1); }
    }
    particleIndex = 0;
    randomValue = *(f32 *)0x216AF4;
    for (; particleIndex < 0x20U; particleIndex++) {
        sp18[0] = random_offset(randomValue);
        sp18[1] = random_offset(randomValue);
        sp18[2] = random_offset(randomValue);
        spawn_particle_type47((s8 *)source + 0x54, sp18);
    }
}

