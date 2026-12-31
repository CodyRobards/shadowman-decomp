extern s32 gParticleVelBase;
extern s32 D_80036B20;
extern s32 D_80036B24;
extern u32 gCappedParticleCount;
extern char D_80036CE0[];
typedef struct { s32 w[3]; } Words3;
void *alloc_zeroed_block(s32, s32, s32);
void *spawn_particle(void *, s32, char *);

/**
 * Spawns a particle if fewer than 8 capped particles are live, otherwise returns NULL. It delegates to
 * spawn_particle for the position/velocity copy, bumps the live count, sets the particle's scale and
 * duration/life (both initially from ROM constants, then duration), clears its state/frame/texture
 * fields and rotation to the base vector, and attaches a zeroed 0x9C-byte aux block (first two words
 * and the last word cleared).
 */
void *spawn_capped_particle(void *position, s32 velocity, f32 duration) {
    char *particle;

    if (gCappedParticleCount < 8) {
    } else {
        return NULL;
    }
    particle = spawn_particle(position, velocity, D_80036CE0);
    if (particle != NULL) {
        u32 count = gCappedParticleCount;
        f32 defaultDuration = *(f32 *)0x215F88;
        f32 particleScale;
        *(f32 *)(particle + 0x50) = defaultDuration;
        *(f32 *)(particle + 0x54) = defaultDuration;
        particleScale = *(f32 *)0x215F8C;
        gCappedParticleCount = count + 1;
        *(s8 *)(particle + 0x73) = 0;
        *(Words3 *)(particle + 0x24) = *(Words3 *)&gParticleVelBase;
        *(s32 *)(particle + 0x1C) = 0;
        *(s32 *)(particle + 0x6C) = 0;
        *(s32 *)(particle + 0x58) = 0;
        *(f32 *)(particle + 0x4C) = particleScale;
        *(Words3 *)(particle + 0xC) = *(Words3 *)position;
        *(f32 *)(particle + 0x54) = duration;
        *(f32 *)(particle + 0x50) = duration;
        *(void **)(particle + 0x44) = alloc_zeroed_block(0x9C, 2, 0);
        {
            void *auxBlock = *(void **)(particle + 0x44);
            if (auxBlock != NULL) {
                *(s32 *)((char *)auxBlock + 4) = 0;
                *(s32 *)((char *)auxBlock + 0) = 0;
                *(s32 *)((char *)auxBlock + 0x98) = 0;
            }
        }
    }
    return particle;
}


