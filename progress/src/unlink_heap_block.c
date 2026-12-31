/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */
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

/* Heap-block descriptor (20 bytes), as in take_free_block: +0x00/+0x04 are
 * the used-list links while taken, +0x08 is the block start address, and
 * the byte at +0x0C is the state (0 = free in the descriptor pool; the
 * rest of that word packs the size, see take_free_block/coalesce_heap_blocks).
 * +0x10 links the descriptor into the free pool. Kept candidate-local:
 * adding it to the shared header breaks take_free_block, which defines
 * its own copy. */
typedef struct HeapBlockDescriptor HeapBlockDescriptor;
struct HeapBlockDescriptor {
    HeapBlockDescriptor *usedNext;
    HeapBlockDescriptor *usedPrev;
    u32 start;
    u8 state;
    u8 pad0D[3];
    HeapBlockDescriptor *poolNext;
};

/* The two pointer words at gHeapBlockHead. unlink_heap_block replaces
 * either one with the removed block's usedNext when it points at it. */
typedef struct {
    HeapBlockDescriptor *first;
    HeapBlockDescriptor *tail;
} HeapBlockHeads;

extern HeapBlockHeads gHeapBlockHead;
extern HeapBlockDescriptor *gCachedFreeDescriptor;

/**
 * Unlinks a heap-block descriptor from the used-block list: splices its
 * usedPrev/usedNext neighbours together, fixes up the list-head words if
 * the block was first or tail, clears its state byte to 0 (free in the
 * descriptor pool) and caches it in gCachedFreeDescriptor, where
 * take_free_block will try it first. Called by coalesce_heap_blocks when
 * merging/freeing blocks and by mem_block_alloc_aligned.
 */
void unlink_heap_block(HeapBlockDescriptor *block) {
    HeapBlockDescriptor *prev;
    HeapBlockDescriptor *next;

    prev = block->usedPrev;
    if (prev != NULL) {
        prev->usedNext = block->usedNext;
    }
    next = block->usedNext;
    if (next != NULL) {
        next->usedPrev = block->usedPrev;
    }
    if (block == gHeapBlockHead.first) {
        gHeapBlockHead.first = block->usedNext;
    }
    if (block == gHeapBlockHead.tail) {
        gHeapBlockHead.tail = block->usedNext;
    }
    block->state = 0;
    gCachedFreeDescriptor = block;
}
