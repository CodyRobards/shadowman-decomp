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

/* Heap block descriptor (16 bytes): next/prev link it into the free or
 * used heap-block list; +8 holds its start address/size/flags. */
typedef struct HeapBlock {
    struct HeapBlock *next;
    struct HeapBlock *prev;
    s32 pad08[2];
} HeapBlock;

extern HeapBlock *gHeapBlockHead;

/**
 * Walks the heap-block list headed by gHeapBlockHead from its head to the end, following each block's
 * next link until NULL. The walk has no stores and no result is used, so it touches every
 * block in the list in the original code; there are no known direct callers.
 */
void walk_first_heap_block_list_to_end(void) {
    HeapBlock *node;

    node = gHeapBlockHead;
    if (node != NULL) {
        do {
            node = node->next;
        } while (node != NULL);
    }
}
