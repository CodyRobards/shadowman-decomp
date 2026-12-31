/* machine draft (m2c) for gcc-2.7.2-kmc -G0 -mips3 -mgp32 -mfp32 -O2, tried by autopilot */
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

CachedAssetEntry *acquire_cached_asset_entry(void *, s32, void (*)(CachedAssetEntry *));
extern CachedAssetEntry *gLastAcquiredAssetEntry;

/**
 * Forwards (archive, entryId, loader) unchanged to acquire_cached_asset_entry -
 * the callers set those argument registers and read the returned entry (its
 * data word at +8 in the texture/anim/shape loaders) - remembers the result in
 * gLastAcquiredAssetEntry, and returns the same entry to the caller.
 */
CachedAssetEntry *acquire_and_remember_asset_entry(void *archive, s32 entryId, void (*loader)(CachedAssetEntry *)) {
    CachedAssetEntry *entry;

    entry = acquire_cached_asset_entry(archive, entryId, loader);
    gLastAcquiredAssetEntry = entry;
    return entry;
}
