typedef struct { u16 ownerId; u16 blockCount; u8 *block; } HeapBlockEntry;
void set_mem(u8 *, s32, s32);
extern HeapBlockEntry *gHeapBlockTable;
extern s32 D_80059898;
extern u32 gHeapBlockCount;

/**
 * Allocates memory from the block heap: the heap is split into 256-byte
 * blocks (one HeapBlockEntry each; ownerId 0xFFFF means free), so an
 * allocation of size bytes needs ceil(size / 256) consecutive free blocks.
 * Finds the first such run, stamps every block in it with ownerId and the
 * run length, zeroes size bytes at the run's first block and returns that
 * block's pointer (NULL when no run fits). Callers (asset/model loading)
 * pass the asset id as ownerId so eviction can reclaim its blocks.
 */
u8 *heap_allocate_blocks(u32 size, s16 ownerId)
{
    u16 blockCount;
    u32 blockIndex;
    u32 runIndex;
    u8 runIsFree;

    blockCount = (size + 0xFF) >> 8;
    D_80059898 = 0;
    for (blockIndex = 0; blockIndex < gHeapBlockCount; blockIndex++) {
    }
    for (blockIndex = 0; blockIndex < gHeapBlockCount; blockIndex++) {
        if (gHeapBlockTable[blockIndex].ownerId == 0xFFFF) {
            runIsFree = 1;
            for (runIndex = 0; runIndex < blockCount; runIndex++) {
                if (gHeapBlockTable[blockIndex + runIndex].ownerId != 0xFFFF) {
                    runIsFree = 0;
                }
            }
            if (runIsFree) {
                for (runIndex = 0; runIndex < blockCount; runIndex++) {
                    gHeapBlockTable[blockIndex + runIndex].ownerId = ownerId;
                    gHeapBlockTable[blockIndex + runIndex].blockCount = blockCount;
                }
                set_mem(gHeapBlockTable[blockIndex].block, 0, size);
                return gHeapBlockTable[blockIndex].block;
            }
        }
    }
    return 0;
}
