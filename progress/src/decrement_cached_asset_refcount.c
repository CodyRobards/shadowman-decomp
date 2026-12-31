/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */
#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

extern M2C_UNK gAssetCacheEndNode;
extern void *gAssetCacheStartNode;

/* Asset-cache entry (0x18 bytes), as in acquire_cached_asset_entry: one
 * loaded asset keyed by (archive, entryId, loader). Kept candidate-local;
 * see the note against moving these into the shared header. */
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
 * Drop one reference to the cached asset for (archive, entryId, loader):
 * walk the cache from the first entry to the end sentinel, and on a match
 * decrement the entry's refCount (never below 1 here). Counterpart to
 * acquire_cached_asset_entry, which bumps the refCount on a hit.
 */
void decrement_cached_asset_refcount(void *archive, s32 entryId, void (*loader)(CachedAssetEntry *)) {
    s32 found;
    u16 refCount;
    CachedAssetEntry *entry;

    entry = gAssetCacheStartNode;
    found = 0;
    if (entry != (CachedAssetEntry *)&gAssetCacheEndNode) {
for (;;)
{
        if ((entry->loader == loader) && (entry->archive == archive) && (entry->entryId == entryId)) {
            found = 1;
        } else {
            entry = entry->next;
            if (entry != (CachedAssetEntry *)&gAssetCacheEndNode) {
                continue;
            }
        }
break;
}
    }
    if (found == 1) {
        refCount = entry->refCount;
        if (refCount != found) {
            entry->refCount = (u16) (refCount - 1);
        }
    }
}
