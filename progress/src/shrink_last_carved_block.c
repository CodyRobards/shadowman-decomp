/* Heap block descriptor as used here: used-list links at +0x00/+0x04, block start
 * address at +0x08, and +0x0C packs the state byte over the 24-bit size. */
typedef struct HeapBlock { struct HeapBlock *usedNext; u32 usedPrev; u32 start; u32 stateAndSize; } HeapBlock;
extern HeapBlock *gCarvedFromBlock;
extern HeapBlock *gLastCarvedBlock;

/**
 * Shrinks the last carved heap block (gLastCarvedBlock, the allocation
 * mem_block_alloc_aligned carved from gCarvedFromBlock) to the 8-aligned
 * requested size, returning the excess tail to the free block it was carved
 * from. Does nothing unless the block at blockStart is that last carved
 * block and the carved-from free block starts immediately after it; then
 * the free block's start moves back by the excess and the two blocks'
 * 24-bit sizes move by the same amount (state bytes preserved).
 */
void shrink_last_carved_block(s32 blockStart, s32 requestedSize) {
    s32 alignedSize;
    s32 lastSize;
    s32 excess;

    alignedSize = (requestedSize + 7) & -8;
    if (gLastCarvedBlock->start == (u32)blockStart) {
        lastSize = gLastCarvedBlock->stateAndSize & 0xFFFFFF;
        if (gCarvedFromBlock->start == gLastCarvedBlock->start + lastSize) {
            excess = lastSize - alignedSize;
            gCarvedFromBlock->start -= excess;
            gCarvedFromBlock->stateAndSize = (gCarvedFromBlock->stateAndSize & 0xFF000000) | (((gCarvedFromBlock->stateAndSize & 0xFFFFFF) + excess) & 0xFFFFFF);
            gLastCarvedBlock->stateAndSize = (gLastCarvedBlock->stateAndSize & 0xFF000000) | (((gLastCarvedBlock->stateAndSize & 0xFFFFFF) - excess) & 0xFFFFFF);
        }
    }
}
