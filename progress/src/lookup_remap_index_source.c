extern s32 D_0023CA48;
extern s32 *acquire_and_remember_asset_entry(s32 a, s32 b, s32 *c);
/**
 * Returns the loaded remap index source for (archive, remapIndex): 0 when remapIndex is -1 (no remap),
 * otherwise word 2 (the loaded data) of the asset-cache entry acquired with loader D_0023CA48. Callers
 * (spawn_actor, apply_weapon_model) pass it to remap_shape_indices to rewrite a shape's indices.
 */
s32 lookup_remap_index_source(s32 archive, s32 remapIndex) {
    if (remapIndex == -1) {
        return 0;
    } else {
        s32 *cacheEntry = acquire_and_remember_asset_entry(archive, remapIndex, &D_0023CA48);
        return cacheEntry[2];
    }
}
