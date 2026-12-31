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

s32 random_next(void);
void *spawn_particle();
extern char gRandomLifetimeParticleTag[];

typedef struct { unsigned char pad_0[12]; float field_C; unsigned char pad_10[92]; int field_6C; } __repair_record_temp_v0;
typedef struct { unsigned char pad_0[80]; float field_50; float field_54; } __repair_record_temp_v0_;
typedef struct { unsigned char pad_0[12]; float size; unsigned char pad_10[64]; float duration; float life; unsigned char pad_58[20]; int unk6C; } RandomLifetimeParticle;
/**
 * Spawn the static particle used by create_effect kind 7: allocate one from
 * spawn_particle at the given position with no velocity and the
 * gRandomLifetimeParticleTag template, then (when the pool is not empty)
 * clear the particle word at +0x6C, set its size from the ROM constant at
 * 0x215E9C, set its life to random_next() % 4 (0-3, computed with the manual
 * negative-remainder fixup below), and set its duration from the ROM
 * constant at 0x215EA0. Returns the particle, or NULL when the pool is empty.
 */
void *spawn_random_lifetime_particle(s32 position) {
    s32 randomValue;
    s32 adjustedRandom;
    void *particle;

    particle = spawn_particle(position, 0, gRandomLifetimeParticleTag);
    if (particle != NULL) {
        ((RandomLifetimeParticle *)particle)->unk6C = 0;
        ((RandomLifetimeParticle *)particle)->size = *(f32 *)0x215E9C;
        adjustedRandom = random_next();
        randomValue = adjustedRandom;
        if (randomValue < 0) {
            adjustedRandom = randomValue + 3;
        }
        ((RandomLifetimeParticle *)particle)->life = M2C_BITWISE(f64, (f32) (randomValue - ((adjustedRandom >> 2) * 4)));
        ((RandomLifetimeParticle *)particle)->duration = *(f32 *)0x215EA0;
    }
    return particle;
}
