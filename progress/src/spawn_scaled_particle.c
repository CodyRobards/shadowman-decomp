extern char D_80036C18[];
s32 random_next(void);
void *spawn_particle(s32, s32, void *);

/**
 * Spawns a particle at position with velocity base velocityBase and the fixed texture at D_80036C18,
 * then initializes it: state byte (+0x73) = 0, size (+0xC) and scale (+0x4C) = size, duration (+0x50)
 * and life (+0x54) = duration, texture/object id (+0x6C) = 0x1C, and frame (+0x58) = random_next() % 3.
 * Returns the particle, or NULL if spawning failed. Used for contact impact effects.
 */
void *spawn_scaled_particle(s32 position, s32 velocityBase, f32 size, f32 duration) {
    s32 randomValue;
    void *particle;

    particle = spawn_particle(position, velocityBase, D_80036C18);
    if (particle != NULL) {
        *(u8 *)((u8 *)particle + 0x73) = 0;
        *(f32 *)((u8 *)particle + 0x50) = duration;
        *(f32 *)((u8 *)particle + 0x54) = duration;
        *(f32 *)((u8 *)particle + 0xC) = size;
        *(f32 *)((u8 *)particle + 0x4C) = size;
        randomValue = random_next();
        *(s32 *)((u8 *)particle + 0x6C) = 0x1C;
        *(f32 *)((u8 *)particle + 0x58) = (f32)(randomValue % 3);
    }
    return particle;
}

