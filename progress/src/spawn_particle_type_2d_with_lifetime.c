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

void *spawn_particle();
extern char D_80036C88[];

/**
 * Spawns a particle at position with velocity (template data at D_80036C88), then configures it: type
 * 0x2D at +0x6C, owned block arg at +0x44, and duration (+0x50) and life (+0x54) both set to the ROM
 * float at 0x215C5C. Used as the second, randomised-velocity particle in
 * burst_six_particles_and_free_node. Returns the particle, or NULL when the pool is empty (args are
 * integer-typed in the original; they hold pointers).
 */
void *spawn_particle_type_2d_with_lifetime(s32 position, s32 velocity, s32 ownedBlock) {
    f32 lifetime;
    void *particle;

    particle = spawn_particle(position, velocity, D_80036C88);
    if (particle != NULL) {
        lifetime = *(f32 *)0x215C5C;
        M2C_FIELD(particle, s32 *, 0x6C) = 0x2D;
        M2C_FIELD(particle, s32 *, 0x44) = ownedBlock;
        M2C_FIELD(particle, f32 *, 0x50) = lifetime;
        M2C_FIELD(particle, f32 *, 0x54) = lifetime;
    }
    return particle;
}

