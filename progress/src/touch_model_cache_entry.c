s32 load_asset_if_needed(s32 index, s32 data);
s32 register_model_cache_ref(void *entry, s32 value);
extern s32 gFrameCounter;
extern char gModelCacheEntries[];
inline static s32 inline_fn(char *arg0)
{
  return (s32) (arg0 + 8);
}

/**
 * Touches a model-cache entry (0x28-byte slots at gModelCacheEntries) for cacheIndex.
 * If the entry is loaded (flags bit 0), stamps its last-used frame (+4) with
 * gFrameCounter and registers callerPtr in the entry's ref-pointer array via
 * register_model_cache_ref, so eviction can clear it. If not loaded, loads the
 * asset with load_asset_if_needed, passing the address of the entry's +8 word
 * as the out-pointer. Called by acquire_object and get_particle_frame_count
 * with the asset id from an acquired-object entry and that entry's address.
 */
void touch_model_cache_entry(s16 cacheIndex, s32 callerPtr)
{
  char *entries = gModelCacheEntries;
  s32 entryOffset = cacheIndex * 0x28;
  char *cacheEntry = entryOffset + entries;
  if (!((*((u16 *) cacheEntry)) & 1))
  {
    load_asset_if_needed(cacheIndex, entryOffset + inline_fn(entries));
    return;
  }
  *((s32 *) (cacheEntry + 4)) = gFrameCounter;
  register_model_cache_ref(cacheEntry, callerPtr);
}
