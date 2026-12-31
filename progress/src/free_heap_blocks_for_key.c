typedef struct { u16 id; s16 unk_02; s32 key; } HeapBlock;
extern HeapBlock *gHeapBlockTable;
extern u32 gHeapBlockCount;

/**
 * Frees the heap blocks for a key (called by evict_model_cache_entry with a
 * model cache entry's key): finds the first block with that key, takes its
 * id, then invalidates every block with that id (id set to 0xFFFF, field at
 * +2 cleared). Does nothing if no block matches. Unlike the texture-heap
 * version, the inner scan restarts from block 0.
 */
void free_heap_blocks_for_key(s32 key) {
    u32 i;
    for (i = 0; i < gHeapBlockCount; i++) {
        if (gHeapBlockTable[i].key == key) {
            u16 id = gHeapBlockTable[i].id;
            for (i = 0; i < gHeapBlockCount; i++) {
                if (gHeapBlockTable[i].id == id) {
                    gHeapBlockTable[i].id = 0xFFFF;
                    gHeapBlockTable[i].unk_02 = 0;
                }
            }
            return;
        }
    }
}
