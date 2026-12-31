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

s32 alloc_zeroed_block(M2C_UNK, M2C_UNK, M2C_UNK);       /* extern */
s32 spawn_randomized_particle(void *);                          /* extern */
M2C_UNK play_sound_by_index(void *, M2C_UNK);             /* extern */

/**
 * Initialises a scattered-particle effect at the effect's position (+0x54): sets both lifetime words
 * (+0x2C/+0x30) to the constant at ROM 0x216788, allocates a zeroed 0x58-byte block (stored at +0xC)
 * and, if allocation succeeds, spawns ten randomized particles into entries at block+0x30, clears the
 * fields at +0x1C and +0x88, and plays sound index 0 at the effect position.
 */
void init_scattered_particle_effect(void *effect) {
    f32 lifetime;
    s32 particleBlock;
    s32 particleOffset;
    u32 particleIndex;

    lifetime = *(f32 *)0x216788;
    M2C_FIELD(effect, f32 *, 0x2C) = lifetime;
    M2C_FIELD(effect, f32 *, 0x30) = lifetime;
    particleBlock = alloc_zeroed_block(0x58, 2, 0);
    M2C_FIELD(effect, s32 *, 0xC) = particleBlock;
    if (particleBlock != 0) {
        particleIndex = 0;
        do {
            particleOffset = particleIndex * 4;
            particleIndex += 1;
            M2C_FIELD((M2C_FIELD(effect, s32 *, 0xC) + particleOffset), s32 *, 0x30) = spawn_randomized_particle(effect + 0x54);
        } while (particleIndex < 0xAU);
        M2C_FIELD(effect, s32 *, 0x1C) = 0;
        M2C_FIELD(effect, s32 *, 0x88) = 0;
        play_sound_by_index(effect, 0);
    }
}

