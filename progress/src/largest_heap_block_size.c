/* machine draft (m2c) for gcc-2.7.2-kmc -G0 -mips3 -mgp32 -mfp32 -O2, tried by autopilot */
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

/* One block in the heap-block list headed by gHeapBlockHead: the next
 * block at +0 and the size word at +0xC, whose top byte holds flags
 * (the size is the low 24 bits, hence the 0xFFFFFF mask below). */
typedef struct HeapBlockNode HeapBlockNode;
struct HeapBlockNode {
    HeapBlockNode *next;
    u8 pad04[8];
    u32 sizeAndFlags;
};

extern HeapBlockNode *gHeapBlockHead;

/**
 * Return the largest block size in the heap-block list headed by
 * gHeapBlockHead: walk every block via its next pointer and keep the
 * biggest size word at +0xC (masked to its low 24 bits). Returns 0
 * when the list is empty.
 */
u32 largest_heap_block_size(void) {
    u32 blockSize;
    u32 largestSize;
    HeapBlockNode *block;

    block = gHeapBlockHead;
    largestSize = 0;
    if (block != NULL) {
        do {
            blockSize = block->sizeAndFlags & 0xFFFFFF;
            if (largestSize < blockSize) {
                largestSize = blockSize;
            }
            block = block->next;
        } while (block != NULL);
    }
    return largestSize;
}
