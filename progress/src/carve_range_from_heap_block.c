/* Heap block descriptor as used here: used-list links at +0x00/+0x04, block start
 * address at +0x08, and +0x0C packs the state byte over the 24-bit size. */
typedef struct HeapBlock { struct HeapBlock *usedNext; u32 usedPrev; u32 start; u32 stateAndSize; } HeapBlock;
typedef struct HeapPool { u32 usedHeadWord; HeapBlock *freeHead; } HeapPool;
s32 func_80103A48(void);
void coalesce_heap_blocks(void);
HeapBlock *take_free_block(void);
void mem_block_append(HeapBlock *, HeapBlock *);
extern HeapPool gHeapBlockHead;
extern s32 gCarvedFromBlock, gLastCarvedBlock;

/**
 * Carves the range [address, address+size) out of the used heap block that
 * contains it: the block shrinks to the prefix before the range, and two new
 * free blocks (the carved range and the remainder after it) are put on the
 * free list, which is then coalesced. Size is rounded up to a multiple of 4.
 * Returns the carved block's start (=address), or 0 if size is 0, there is no
 * used block, or no used block contains the range. Note two descriptors are
 * taken from the free pool before the search, as in the original code.
 */
s32 carve_range_from_heap_block(u32 address, s32 size) {

 HeapBlock *block, *carvedBlock, *remainderBlock;
 s32 alignedSize;
 s32 carvedSize;
 alignedSize = (size + 3) & -4;
 size = alignedSize;
 if (!size) return 0;
 block = *(HeapBlock **)&gHeapBlockHead;
 carvedBlock = take_free_block();
 remainderBlock = take_free_block();
 if (!block) return 0;

 do {
   if (address >= block->start && block->start + (block->stateAndSize & 0xFFFFFF) >= (address + size)) {
     carvedBlock->start = address;
     carvedSize = size & 0xFFFFFF;
     carvedBlock->stateAndSize = (carvedBlock->stateAndSize & 0xFF000000) | carvedSize;
     remainderBlock->start = (address + size);
     remainderBlock->stateAndSize = (remainderBlock->stateAndSize & 0xFF000000) | ((block->start + (block->stateAndSize & 0xFFFFFF) - (address + size)) & 0xFFFFFF);
     block->stateAndSize = (block->stateAndSize & 0xFF000000) | ((address - block->start) & 0xFFFFFF);
     do { if (gHeapBlockHead.freeHead == 0) gHeapBlockHead.freeHead = carvedBlock;
     else mem_block_append(carvedBlock, gHeapBlockHead.freeHead); } while (0);
     if (gHeapBlockHead.freeHead != 0) mem_block_append(remainderBlock, *(HeapBlock **)&gHeapBlockHead);
     gLastCarvedBlock = 0;
     gCarvedFromBlock = 0;
     coalesce_heap_blocks();
     return carvedBlock->start;
   }
   block = block->usedNext;
 } while (block);
 return 0;
}
