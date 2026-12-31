extern s32 gLightSpawnCounter;
extern char gFlareParticleType[];
void *spawn_particle(void *, void *, char *);

/**
 * Spawns a flare/light particle at position (velocity NULL, flare particle
 * template), returning NULL when the particle pool is empty. On success it
 * stores the colour bytes at +0x68/+0x69/+0x6A, clears the byte at +0x73,
 * stores radius at +0x4C, zeroes the words at +0x54 and +0x58, and takes the
 * next gLightSpawnCounter value (incrementing the counter), storing that
 * value mod 8 as a float phase at +0x5C. Used for create_effect kind 5
 * lights and the four attached lights in update_switch_actor.
 */
void *spawn_light(void *position, f32 radius, s8 red, s8 green, s8 blue) {
    s32 spawnIndex;
    s32 adjustedIndex;
    void *particle;

    particle = spawn_particle(position, NULL, gFlareParticleType);
    if (particle != NULL) {
        *(s8 *)((u8 *)particle + 0x68) = red;
        *(s8 *)((u8 *)particle + 0x69) = green;
        *(s8 *)((u8 *)particle + 0x6A) = blue;
        *(s8 *)((u8 *)particle + 0x73) = 0;
        spawnIndex = gLightSpawnCounter;
        *(f32 *)((u8 *)particle + 0x4C) = radius;
        *(s32 *)((u8 *)particle + 0x54) = 0;
        *(s32 *)((u8 *)particle + 0x58) = 0;
        adjustedIndex = spawnIndex;
        gLightSpawnCounter = spawnIndex + 1;
        if (spawnIndex < 0) {
            adjustedIndex = spawnIndex + 7;
        }
        *(f32 *)((u8 *)particle + 0x5C) = (f32)(spawnIndex - ((adjustedIndex >> 3) * 8));
    }
    return particle;
}
