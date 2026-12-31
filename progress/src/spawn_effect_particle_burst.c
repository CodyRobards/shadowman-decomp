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

s32 random_next();                                /* extern */
f32 random_offset(f32);                             /* extern */
f32 random_scaled(f32);                             /* extern */
M2C_UNK spawn_effect_particle_full(f32 *, f32 *, f32, f32, f32, s32, f32, s32, s32, s32, s32); /* extern */
M2C_UNK init_effect_lifetime();                            /* extern */

/* Warning: Gap in callee-saved word stack region.
 * Saved: [0x50, 0x54, 0x58, 0x5c, 0x60, 0x70, 0x74, 0x80, 0x84, 0x90, 0x94], gap at: 0x64. */
typedef struct { f32 x, y, z; } F32x3;
/**
 * Refreshes the emitter's fields (init_effect_lifetime), then spawns six effect particles (object 0x1C)
 * around the emitter position at +0x54: each gets a randomized position offset, velocity, size and
 * life, a random starting frame 0-2 and white RGB. Called through a table, not directly.
 */
void spawn_effect_particle_burst(void *emitter) {
    f32 position[3];
    f32 velocity[3];
    f32 particleLife;
    f32 particleSize;
    f32 positionJitter;
    f32 sizeBase;
    f32 velocityYBase;
    f32 velocityJitter;
    u32 count;

    init_effect_lifetime(emitter);
    count = 0;
    positionJitter = *(f32 *)0x216AA0;
    velocityJitter = *(f32 *)0x216AA4;
    velocityYBase = *(f32 *)0x216AA8;
    sizeBase = *(f32 *)0x216AAC;
    do {
        *(F32x3 *)&position[0] = *(F32x3 *)((char *)(emitter) + 0x54);
        position[0] += random_offset(positionJitter);
        position[2] += random_offset(positionJitter);
        position[1] += random_offset(*(f32 *)0x216AB0);
        velocity[0] = random_offset(velocityJitter);
        velocity[2] = random_offset(velocityJitter);
        velocity[1] = random_scaled(velocityYBase) + velocityYBase;
        particleSize = random_scaled(sizeBase) + sizeBase;
        count += 1;
        particleLife = random_offset(positionJitter) + *(f32 *)0x216AB4;
        spawn_effect_particle_full(position, velocity, 0.985f, particleSize, particleLife, 0x1C, (f32) (random_next() % 3), 0xFF, 0xFF, 0xFF, 1);
    } while (count < 6U);
}

