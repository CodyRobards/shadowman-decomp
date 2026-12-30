/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */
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

void *spawn_particle();
extern char gGlowParticleTemplate[];

/**
 * Allocates a glow particle at position (spawn_particle with the glow template, no velocity). If the
 * pool gave one, sets both size fields (+0x50/+0x54) to particleSize, sets flag bit 4 at +0x72, stores
 * lifetime at +0x60 (or the default ROM constant at 0x215E30 when lifetime is 0), and stores the
 * colour bytes at +0x68/+0x69/+0x6A. Returns the particle or NULL; most callers ignore it.
 */
void *spawn_glow_particle(s32 position, f32 particleSize, f32 lifetime, s8 colorRed, u8 colorGreen, u8 colorBlue) {
    void *particle;

    particle = spawn_particle(position, 0, gGlowParticleTemplate);
    if (particle != NULL) {
        M2C_FIELD(particle, f32 *, 0x50) = particleSize;
        M2C_FIELD(particle, f32 *, 0x54) = particleSize;
        M2C_FIELD(particle, u8 *, 0x72) |= 4;
        if (lifetime != 0.0f) {
            M2C_FIELD(particle, f32 *, 0x60) = lifetime;
        } else {
            M2C_FIELD(particle, f32 *, 0x60) = *(f32 *)(f32 *)0x215E30;
        }
        M2C_FIELD(particle, s8 *, 0x68) = colorRed;
        M2C_FIELD(particle, u8 *, 0x69) = colorGreen;
        M2C_FIELD(particle, u8 *, 0x6A) = colorBlue;
    }
    return particle;
}

