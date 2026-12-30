s32 asset_length(s32, s16);
s32 allocate_texture_heap_block(s32, u16);
void unpack_archive_entry_sync(s16, s32, s32, void *);
void rebase_texture_pointers(s32, s32);
void update_texture_table_pointers(void *, s32);
extern s32 gEntryUnpackReplyQueue;
extern s32 gFrameCounter;
extern s32 gTextureHeapFailedAllocSize;

/**
 * Loads a texture-table entry (byte offsets: +0 archive offset, +4 entry id, +6 flags, +0x18 heap
 * owner id, +0x1C load frame) into the texture heap if its loaded flag (bit 1) is clear: sizes the
 * asset, allocates a heap block tagged with the entry's owner id, unpacks the archive entry into it
 * synchronously, rebases texture pointers to the block, stamps the entry loaded with the current
 * frame, and updates the texture table. On allocation failure it records the needed size in
 * gTextureHeapFailedAllocSize and returns so the caller can compact and retry.
 */
void load_texture_entry_into_heap(u8 *entry) {
    s32 assetSize;
    s32 heapBlock;
    s32 g;
    u16 entryFlags;

    if (!(*(u16 *)(entry + 6) & 2)) {
        assetSize = asset_length(*(s32 *)(entry + 0), *(s16 *)(entry + 4));
        heapBlock = allocate_texture_heap_block(assetSize, *(u16 *)(entry + 0x18));
        if (heapBlock == 0) {
            gTextureHeapFailedAllocSize = assetSize;
            return;
        }
        unpack_archive_entry_sync(*(s16 *)(entry + 4), heapBlock, *(s32 *)(entry + 0), &gEntryUnpackReplyQueue);
        rebase_texture_pointers(0, heapBlock);
        g = gFrameCounter;
        entryFlags = *(u16 *)(entry + 6);
        *(u16 *)(entry + 6) = entryFlags | 2;
        *(s32 *)(entry + 0x1C) = g;
        update_texture_table_pointers(entry, heapBlock);
    }
}

