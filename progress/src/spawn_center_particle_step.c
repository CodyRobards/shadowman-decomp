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

/* One 0x14-byte step of the script this handler runs: screen position
 * at +8/+0xC and a size at +0x10 that only takes effect from 0xC9 up. */
typedef struct {
    char pad00[8];
    s32 screenX;
    s32 screenY;
    s32 particleSize;
} CenterParticleStep;

/* Particle returned by spawn_center_screen_particle: position x/y at
 * +0/+4 (overwritten here) and the two size fields at +0x50/+0x54. */
typedef struct {
    f32 x;
    f32 y;
    char pad08[0x48];
    f32 sizeDuration;
    f32 sizeLife;
} CenterScreenParticle;

CenterScreenParticle *spawn_center_screen_particle(void);
extern s32 D_8007C2AC;

/**
 * Runs one center-screen-particle script step: spawns a particle,
 * moves it to the step's screen position (screenX/screenY, converted
 * from int), and when the step's particleSize is at least 0xC9 sets
 * both of the particle's size fields to it. Sets D_8007C2AC to 1 and
 * returns the next step (step + 0x14 bytes). Called through a table.
 */
void *spawn_center_particle_step(CenterParticleStep *step) {
    CenterScreenParticle *particle;
    s32 size;

    particle = spawn_center_screen_particle();
    if (particle != NULL) {
        particle->x = (f32) step->screenX;
        particle->y = (f32) step->screenY;
        size = step->particleSize;
        if (size >= 0xC9) {
            particle->sizeLife = (f32) size;
            particle->sizeDuration = (f32) size;
        }
    }
    D_8007C2AC = 1;
    return (s8 *) step + 0x14;
}
