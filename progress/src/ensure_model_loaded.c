s32 evict_oldest_model_entry();
void register_model_cache_ref(void *arg0, s32 *arg1);
void load_model_from_archive();
extern char gModelArchive[];
extern s32 gFrameCounter;
extern char gModelCacheEntries[];

/* One slot of the 500-entry model cache (0x28 bytes): flags bit 0 marks the
 * model loaded, time is the frame it was last used, data points at the loaded
 * model data (and at the slot-pointer array register_model_cache_ref fills). */
typedef struct {
    u16 flags;
    s32 time;
    s32 *data;
    char pad[0x1C];
} ModelCacheEntry;

/**
 * Ensures the model for a cache index is loaded into the caller's slot.
 * If the entry is already loaded, registers the slot and copies the model
 * pointer out. Otherwise registers the slot and loads from the model
 * archive (tagging the load with the index); if that fails because the
 * cache is full, evicts the oldest loaded entry and retries, giving up
 * when nothing can be evicted or the entry meanwhile became loaded.
 */
void ensure_model_loaded(s16 index, s32 *modelSlot)
{
    ModelCacheEntry *entries = (ModelCacheEntry *) gModelCacheEntries;
    ModelCacheEntry *entry = &entries[index];

    if (entry->flags & 1) {
        register_model_cache_ref(entry, modelSlot);
        *modelSlot = *entry->data;
        entry->time = gFrameCounter;
        return;
    }
    for (;;) {
        register_model_cache_ref(entry, modelSlot);
        load_model_from_archive(gModelArchive, index, -1, modelSlot, 0, ((index + 0x1F4) << 8) | 3);
        if (*modelSlot != 0) {
            entry->flags |= 3;
            entry->time = gFrameCounter;
            return;
        }
        if (!(evict_oldest_model_entry() & 0xFF) || (entry->flags & 1)) {
            return;
        }
    }
}
