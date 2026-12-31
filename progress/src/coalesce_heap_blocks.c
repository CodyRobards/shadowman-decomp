typedef struct Block {
    struct Block *next;
    struct Block *prev;
    u32 addr;
    u32 tag : 8;
    u32 size : 24;
} Block;
extern Block *gHeapBlockHead;
void unlink_heap_block(Block *);
s32 count_heap_blocks(void);
Block **find_scratch_space(s32);

/**
 * Coalesces the heap block list. First unlinks every zero-size block, then gathers the remaining
 * blocks into scratch space (find_scratch_space, sized for one pointer per block via
 * count_heap_blocks), bubble-sorts them by address, and repeatedly merges any block whose end
 * (addr+size) meets the next block's start, unlinking the absorbed block and restarting the scan.
 * Called from mem_block_free before a block is freed.
 */
void coalesce_heap_blocks(void) {
    Block *currentBlock;
    Block *next;
    Block *block;
    Block *nextBlock;
    Block **sortedBlocks;
    s16 blockCount;
    s16 index;
    s16 shiftIndex;
    u8 swapped;

    if (gHeapBlockHead != NULL) {
        for (block = gHeapBlockHead; block != NULL; block = nextBlock) {
            nextBlock = block->next;
            if (block->size == 0) {
                unlink_heap_block(block);
            }
        }
        sortedBlocks = find_scratch_space((s16)count_heap_blocks() * 4);
        if (sortedBlocks != NULL) {
            blockCount = 0;
            for (block = gHeapBlockHead; block != NULL; block = block->next) {
                sortedBlocks[blockCount++] = block;
            }
            do {
                swapped = 0;
                for (index = 0; index < blockCount - 1; index++) {
                    currentBlock = sortedBlocks[index];
                    block = sortedBlocks[index + 1];
                    if (currentBlock->addr > block->addr) {
                        swapped = 1;
                        sortedBlocks[index] = block;
                        sortedBlocks[index + 1] = currentBlock;
                    }
                }
            } while (swapped);
            for (index = 0; index < blockCount - 1;) {
                block = sortedBlocks[index];
                nextBlock = sortedBlocks[index + 1];
                if (block->addr + block->size == nextBlock->addr) {
                    block->size += nextBlock->size;
                    unlink_heap_block(nextBlock);
                    for (shiftIndex = index + 1; shiftIndex < blockCount - 1; shiftIndex++) {
                        sortedBlocks[shiftIndex] = sortedBlocks[shiftIndex + 1];
                    }
                    index = 0;
                    blockCount--;
                } else {
                    index++;
                }
            }
        }
    }
}

