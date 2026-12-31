s32 *mem_block_alloc_zeroed(s32, s32, s32);
extern s32 gAssetCacheEndNode;
extern s32 *gAssetCacheLastEntry;
extern s32 gAssetCacheStartNode;

/* Asset-cache entry (0x18 bytes): one loaded asset (data, filled in by the
 * loader callback) keyed by (archive, entryId, loader) in the doubly-linked
 * cache between the gAssetCacheStartNode and gAssetCacheEndNode sentinels. */
typedef struct CachedAssetEntry CachedAssetEntry;
struct CachedAssetEntry {
    CachedAssetEntry *next;
    CachedAssetEntry *prev;
    void *data;
    void (*loader)(CachedAssetEntry *);
    void *archive;
    s16 entryId;
    u16 refCount;
};

/**
 * Return the asset-cache entry for (archive, entryId, loader), creating it
 * on first use: the cache is searched backwards from the last entry, and a hit
 * just bumps the entry's refCount. On a miss a zeroed entry is allocated,
 * linked in at the end of the cache with refCount 1, and loader(entry) is
 * called to load the asset into entry->data (the texture-bank, anim-track and
 * shape loaders work this way). Returns NULL if the allocation fails.
 */
CachedAssetEntry *acquire_cached_asset_entry(void *archive, s32 entryId, void (*loader)(CachedAssetEntry *)) {
    CachedAssetEntry *newEntry;
    CachedAssetEntry *entry;
    CachedAssetEntry *result;
    s32 found;

    entry = (CachedAssetEntry *)gAssetCacheLastEntry;
    found = 0;
    if (entry != (CachedAssetEntry *)&gAssetCacheStartNode) {
        for (;;) {
            if (entry->loader == loader && entry->archive == archive && entry->entryId == entryId) found = 1;
            else {
              entry = entry->prev;
              if (entry != (CachedAssetEntry *)&gAssetCacheStartNode) continue;
            }
            break;
        }
    }
    if (found == 0) {
        entry = (CachedAssetEntry *)&gAssetCacheEndNode;
    }
    if (found == 1) {
        entry->refCount = entry->refCount + 1;
        return entry;
    }
    do { newEntry = (CachedAssetEntry *)mem_block_alloc_zeroed(0x18, 2, 0); } while (0);
    result = NULL;
    if (newEntry != NULL) {
        newEntry->prev = entry->prev;
        newEntry->next = entry;
        entry->prev->next = newEntry;
        entry->prev = newEntry;
        newEntry->archive = archive;
        newEntry->entryId = entryId;
        newEntry->loader = loader;
        newEntry->refCount = 1;
        if (loader != NULL) {
            loader(newEntry);
        }
        result = newEntry;
    }
    return result;
}
