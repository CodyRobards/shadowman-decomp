extern void mem_block_free(s32);

/* Light pool entry, the slice this check uses (same +4 position and +0x20
 * lastPos that accumulate_light_shades reads and rewrites):
 *   position     current light position at +4
 *   lastPos      position baked into the cached shades at +0x20
 *   cachedBlock  allocated block tied to those shades at +0x34, freed and
 *                cleared when the light has moved (kept s32: that is how
 *                this TU declares mem_block_free) */
typedef struct {
    u8 pad00[4];
    f32 position[3];
    u8 pad10[0x20 - 0x10];
    f32 lastPos[3];
    u8 pad2C[0x34 - 0x2C];
    s32 cachedBlock;
} LightEntryCache;

/**
 * Tells whether a light pool entry's cached shades are still usable.
 * Returns 0 when there is no cached block, or when the light has moved:
 * any axis of position (+4) differing from lastPos (+0x20) by more than
 * the ROM double at 0x202408 frees the block at +0x34, clears it, and the
 * caller then re-accumulates the shades. Returns 1 when the position is
 * unchanged, so the caller can reuse the cached shades directly.
 */
s32 is_light_entry_cache_valid(LightEntryCache *light) {
    if (light->cachedBlock == 0) {
        return 0;
    }
    if (*(f64 *)0x202408 < fabs((f64)(light->position[0] - light->lastPos[0]))
        || *(f64 *)0x202408 < fabs((f64)(light->position[1] - light->lastPos[1]))
        || *(f64 *)0x202408 < fabs((f64)(light->position[2] - light->lastPos[2]))) {
        mem_block_free(light->cachedBlock);
        light->cachedBlock = 0;
        return 0;
    }
    return 1;
}
