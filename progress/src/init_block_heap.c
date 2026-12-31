extern u32 gRamSize;
extern void *gHeapBlockTable;
extern void *gHeapBlockData;
extern u32 gHeapBlockCount;
extern u32 gModelCacheEntries;
void *mem_block_alloc_zeroed(s32, s32, s32);
void set_mem(void *, s32, s32);
void clear_block_heap_state(void);

/**
 * Initialises the block heap used by heap_allocate_blocks: clears the heap globals, zeroes 0x4E20
 * bytes of the model cache area, then sizes the heap by RAM (0x400 blocks of 256 bytes when RAM
 * exceeds 4 MB, else 0x200). It allocates the descriptor table and the block data pool, and marks
 * every descriptor free (owner 0xFFFF) pointing at its own 256-byte block.
 */
void init_block_heap(void) {
    u32 blockIndex;
    u8 *blockData;
    u16 *entry;

    clear_block_heap_state();
    set_mem(&gModelCacheEntries, 0, 0x4E20);
    if (gRamSize > 0x400000) {
        gHeapBlockCount = 0x400;
    } else {
        gHeapBlockCount = 0x200;
    }
    gHeapBlockTable = mem_block_alloc_zeroed(gHeapBlockCount * 8, 3, 0);
    blockData = mem_block_alloc_zeroed(gHeapBlockCount << 8, 3, 0);
    blockIndex = 0;
    gHeapBlockData = blockData;
    if (gHeapBlockCount != 0) {
        u16 freeOwnerId = 0xFFFF;
        u32 blockCount = gHeapBlockCount;
        entry = gHeapBlockTable;
        __repair_rows: {
            do { { entry[0] = freeOwnerId;
            ((u8 **)entry)[1] = blockData;
            blockData += 0x100;
            entry[1] = 0; }
} while (0);
            entry += 4;/*__repair_loop_weight*/do {do {do {
            blockIndex++;} while (0);} while (0);} while (0);
        }
if (blockIndex < blockCount) goto __repair_rows;
    }
}
