typedef struct {
  unsigned char pad_0[52];
  float floor;
  unsigned char pad_38[20];
  float size;
  float unk50;
  unsigned char pad_54[8];
  float unk5C;
} AmbientParticle;
extern char gAmbientParticleTemplate[];
s32 random_next(void);
void *spawn_particle(s32, s32, void *);

/**
 * Spawn an ambient particle at position with the given velocity (both
 * copied into the particle by spawn_particle, which links it into the
 * active list and returns NULL when the particle pool is empty).
 * Sets the particle's unk50 and size fields from ROM float constants,
 * its floor height to waterLevel (callers pass gWaterLevel), and unk5C
 * to random_next() % 360 as a float. Returns the particle or NULL.
 */
void *spawn_ambient_particle(s32 position, s32 velocity, f32 waterLevel) {
    AmbientParticle *particle;
    s32 randomValue;
    particle = spawn_particle(position, velocity, gAmbientParticleTemplate);
    if (particle != NULL) {
        particle->unk50 = *(f32 *)0x21591C;
        particle->size = *(f32 *)0x215920;
        randomValue = random_next();
        particle->floor = waterLevel;
        particle->unk5C = (f32)(randomValue - (randomValue / 360) * 360);
    }
    return particle;
}
