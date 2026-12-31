typedef struct {
    u32 hi : 9;
    u32 mid : 7;
    u32 lo : 16;
    u32 unk4;
    u32 data;
    u32 ptr;
} AssetRelocEntry;

typedef struct {
    u16 flags;
    u16 unk2;
    u32 lastUsedFrame;
    u8 pad[0x20];
} AssetSlot;

extern u32 gTextureBankEntryCount;
extern u8 gModelArchive[];
extern u8 gEntryUnpackReplyQueue[];
extern u32 gFrameCounter;
extern AssetSlot gModelCacheEntries[];
s32 asset_length(void *, s16);
void *heap_allocate_blocks(s32, u16);
void register_model_cache_ref(AssetSlot *, void **);
void unpack_archive_entry_sync(s16, void *, void *, void *);
u8 evict_oldest_model_entry(void);

/**
 * Ensures asset assetId is loaded into its slot. While the slot's loaded
 * flag (bit 0) is clear, it allocates asset-sized memory (heap_allocate_blocks,
 * evicting the least-recently-used loaded slot via evict_oldest_model_entry when the
 * allocation fails), prepares the load, then relocates the asset: every
 * entry's ptr is rebased by the allocation address, its data word is
 * rebased only when non-zero, and its mid bitfield is cleared. The first
 * entry's data word (>> 4) is the entry count, kept in gTextureBankEntryCount and
 * returned. The slot is marked loaded and stamped with the current frame
 * counter gFrameCounter for LRU eviction. Returns 0 if the asset was already
 * loaded or could not be loaded (*outData is set to NULL in that case).
 */
u32 load_asset_if_needed(s16 assetId, void **outData) {
    AssetRelocEntry *assetEntries;
    u32 entryIndex;

    while (!(gModelCacheEntries[assetId].flags & 1)) {
        assetEntries = heap_allocate_blocks(asset_length(gModelArchive, assetId), assetId);
        register_model_cache_ref(&gModelCacheEntries[assetId], outData);
        if (assetEntries != NULL) {
            *outData = assetEntries;
            unpack_archive_entry_sync(assetId, assetEntries, gModelArchive, gEntryUnpackReplyQueue);
            gTextureBankEntryCount = assetEntries->data >> 4;
            for (entryIndex = 0; entryIndex < gTextureBankEntryCount; entryIndex++) {
                if (assetEntries[entryIndex].data != 0) {
                    assetEntries[entryIndex].data += ((u32)assetEntries >> 1) << 1;
                }
                assetEntries[entryIndex].ptr += (u32)assetEntries;
                assetEntries[entryIndex].mid = 0;
            }
            gModelCacheEntries[assetId].flags |= 1;
            gModelCacheEntries[assetId].lastUsedFrame = gFrameCounter;
            return gTextureBankEntryCount;
        }
        if (!evict_oldest_model_entry()) {
            *outData = NULL;
            break;
        }
    }
    return 0;
}
