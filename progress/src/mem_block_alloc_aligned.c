/* Heap block descriptor (16 bytes): a free gap in the heap (in the head
 * list) or a tracked allocation (in the used list). The word at +0x0C packs
 * an 8-bit flag set over a 24-bit byte size: flag bit 0 marks a descriptor
 * taken from the pool by take_free_block. */
typedef struct HeapBlock {
    struct HeapBlock *next;
    struct HeapBlock *prev;
    u32 start;
    u32 flags : 8;
    u32 size : 24;
} HeapBlock;
typedef struct { HeapBlock *head; HeapBlock *used; } HeapBlockLists;
extern HeapBlockLists gHeapBlockHead;
extern HeapBlock *gCarvedFromBlock;
extern HeapBlock *gLastCarvedBlock;
void coalesce_heap_blocks(void);
HeapBlock *take_free_block(void);
void unlink_heap_block(HeapBlock *);
void mem_block_append(HeapBlock *, HeapBlock *);

/**
 * Allocates `size` bytes aligned to 1 << shift from the first free heap
 * block that can hold the aligned request, and returns its address (0 if
 * nothing fits). The padding needed to align the block's start counts
 * against the free block. With flag bit 3 (8) set the memory is carved
 * untracked: the free block just shrinks and no descriptor, and no
 * last-carved record, is left behind. Otherwise a descriptor from
 * take_free_block is linked into the used list, filled in with the
 * address, size and flags, remembered as the last-carved pair
 * (gLastCarvedBlock/gCarvedFromBlock, which the shrink helper trims
 * between), and its address is returned; the descriptor is handed back
 * with unlink_heap_block when no block fits.
 */
u32 mem_block_alloc_aligned(u32 size, s32 shift, s32 unused, s32 flags) {
    HeapBlock *freeBlock;
    HeapBlock *newBlock;
    u32 align = 1 << shift;
    u32 aligned;
    u32 need;
    u32 addr;

    if (flags & 8) {
        for (freeBlock = gHeapBlockHead.head; freeBlock != NULL; freeBlock = freeBlock->next) {
            if (freeBlock->size >= size) {
                addr = freeBlock->start; aligned = (addr + (align - 1)) & -align;
                need = size + (aligned - addr);
                if (freeBlock->size >= need) {
                    freeBlock->start += need;
                    gLastCarvedBlock = NULL;
                    gCarvedFromBlock = NULL;
                    freeBlock->size -= need;
                    coalesce_heap_blocks();
                    return aligned;
                }
            }
        }
    } else {
        freeBlock = gHeapBlockHead.head;
        newBlock = take_free_block();
        for (; freeBlock != NULL; freeBlock = freeBlock->next) {
            if (freeBlock->size >= size) {
                addr = freeBlock->start; aligned = (addr + (align - 1)) & -align;
                need = size + (aligned - addr);
                if (freeBlock->size >= need) {
                    if (gHeapBlockHead.used != NULL) {
                        mem_block_append(newBlock, gHeapBlockHead.used);
                    } else {
                        gHeapBlockHead.used = newBlock;
                    }
                    newBlock->start = aligned;
                    newBlock->size = size;
                    newBlock->flags |= flags;
                    gLastCarvedBlock = newBlock;
                    gCarvedFromBlock = freeBlock;
                    freeBlock->start += need;
                    freeBlock->size -= need;
                    coalesce_heap_blocks();
                    return newBlock->start;
                }
            }
        }
        unlink_heap_block(newBlock);
    }
    return 0;
}
