extern char gEffectDelta[];
void *alloc_zeroed_block(s32, s32, s32, s32);
s32 random_next();
f32 random_offset(f32);
f32 random_scaled(f32);
void *spawn_particle(void *, f32 *, s32 *);
extern s32 D_80036CB8;
extern s32 gEffectFrameTimes;

/**
 * Effect emitter callback (called through a table, like the other effect
 * updates): decrements and clamps the emitter's timer at +0x54 by the frame
 * delta, builds a random spawn offset — x and z from random_offset, y from
 * random_scaled, each nudged by a sign-dependent ROM constant — and spawns a
 * particle at the emitter's position with that offset. The new particle gets
 * full life and duration (the same ROM constant at +0x50/+0x54), a random
 * model variant at +0x6C (random % 22), a zeroed 0xBC-byte block at +0x44
 * (allocated with variant random / 22) whose first two words are cleared, and
 * flag bit 8 set at +0x72. The raw offset casts are kept as in the matching
 * original.
 */
void spawn_random_offset_particle(void *emitter) {
    f32 spawnOffset[3];
    f32 remaining;
    f32 valueX;
    f32 valueY;
    f32 valueZ;
    f32 radius;
    s32 randomValue;
    void *particle;
    void *block;

    remaining = *((f32 *)((char *)emitter + 0x54)) - *((f32 *)((char *)&gEffectDelta));
    *((f32 *)((char *)emitter + 0x54)) = remaining;
    if (remaining <= 0.0f) {
        *((f32 *)((char *)emitter + 0x54)) = 0.0f;
    }
    radius = *((f32 *)0x21606C);
    valueX = random_offset(radius);
    spawnOffset[0] = valueX;
    if (valueX < 0.0f) {
        spawnOffset[0] = valueX - *((f32 *)0x216070);
    }
    if (spawnOffset[0] > 0.0f) {
        spawnOffset[0] += *((f32 *)0x216074);
    }
    valueY = random_scaled(radius);
    spawnOffset[1] = valueY;
    if (valueY < 0.0f) {
        spawnOffset[1] = valueY - *((f32 *)0x216078);
    }
    if (spawnOffset[1] > 0.0f) {
        spawnOffset[1] += *((f32 *)0x21607C);
    }
    valueZ = random_offset(radius);
    spawnOffset[2] = valueZ;
    if (valueZ < 0.0f) {
        spawnOffset[2] = valueZ - *((f32 *)0x216080);
    }
    if (spawnOffset[2] > 0.0f) {
        spawnOffset[2] += *((f32 *)0x216084);
    }
    particle = spawn_particle(emitter, spawnOffset, &D_80036CB8);
    if (particle != NULL) {
        f32 lifeSpan = *((f32 *)0x216088);
        *((f32 *)((char *)particle + 0x50)) = lifeSpan;
        *((f32 *)((char *)particle + 0x54)) = lifeSpan;
        randomValue = random_next();
        *((s32 *)((char *)particle + 0x6C)) = randomValue % 22;
        *((void **)((char *)particle + 0x44)) = alloc_zeroed_block(0xBC, 2, 0, randomValue / 22);
        *((u8 *)((char *)particle + 0x72)) = *((u8 *)((char *)particle + 0x72)) | 8;
        block = *((void **)((char *)particle + 0x44));
        if (block != NULL) {
            *((s32 *)((char *)block + 4)) = 0;
            *((s32 *)((char *)block + 0)) = 0;
        }
    }
}
