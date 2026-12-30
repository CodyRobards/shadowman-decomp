typedef struct Node80296A28 {
    u8 pad_00[0x3C];
    struct Node80296A28 *next;
    u8 pad_40[0x34];
} Node80296A28;
typedef struct { u8 r, g, b, a; } Color80296A28;
typedef struct { s32 unk_0; s32 unk_4; } Pair80296A28;
void *memBlockAllocZeroed(s32, s32, s32);
void init_trail_set();
extern s8 gEmitterSoundActive;
extern s32 D_80036B08;
extern s32 D_80036B0C;
extern Pair80296A28 gEmitterSounds;
extern Color80296A28 gParticleColorRed;
extern Color80296A28 gParticleColorGrey;
extern s32 gAmbientFx;
extern Color80296A28 D_8007BAD8;
extern s32 D_8007BAE0;
extern s32 D_8007BAE4;
extern s32 gActiveParticles;
extern void *gFlareEntries;
extern Color80296A28 gEffectColors[];
extern Node80296A28 *D_8007BB1C;
extern s32 gFlareCount;
extern Node80296A28 *D_8007BB28;
extern u8 D_8007BB30[];

void init_particle_and_flare_effects(void) {
    Node80296A28 *pool;
    s32 i;
    u8 *flags;

    init_trail_set();
    D_8007BAE0 = 0;
    gFlareCount = 0;
    gFlareEntries = memBlockAllocZeroed(0x708, 2, 0);
    pool = memBlockAllocZeroed(0xB540, 2, 0);
    D_8007BB1C = pool;
    D_8007BB28 = pool;
    gActiveParticles = 0;
    for (i = 0; i < 399; i++) {
        pool[i].next = &pool[i + 1];
    }
    D_8007BB1C[i].next = 0;
    i = 21;
    flags = &D_8007BB30[i];
    do {
        *flags = 0;
        i--;
        flags--;
    } while (i >= 0);
    D_80036B08 = 0;
    D_80036B0C = 0;
    gAmbientFx = 0;
    gEmitterSounds.unk_4 = 0;
    gEmitterSoundActive = 0;
    gEmitterSounds.unk_0 = 0;
    D_8007BAE4 = 0;
    gParticleColorGrey.b = 0x9D;
    gParticleColorGrey.r = 0x9D;
    gParticleColorGrey.g = 0x9D;
    gParticleColorGrey.a = 0xFF;
    D_8007BAD8.r = D_8007BAD8.g = D_8007BAD8.b = 0xFF;
    D_8007BAD8.a = 0x80;
    gParticleColorRed.r = 0x64;
    gParticleColorRed.g = 0;
    gParticleColorRed.b = 0;
    for (i = 0; i < 4; i++) {
        gEffectColors[i].a = 0xFF;
        gEffectColors[i].b = 0xFF;
        gEffectColors[i].r = 0xFF;
        gEffectColors[i].g = 0xFF;
    }
}

