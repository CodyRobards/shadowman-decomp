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

/**
 * Appends a heap block to the tail of a doubly-linked heap-block list:
 * walks list's next links to the last node, then points that tail's
 * next at block and block's prev back at the tail. Does nothing when
 * list is NULL (callers then set the list head themselves). Called by
 * the heap allocator when linking a new descriptor into the used/free
 * lists.
 */
void mem_block_append(HeapBlock *block, HeapBlock *list) {
    HeapBlock *node;
    HeapBlock *tail;

    node = list;
    tail = NULL;
    if (node != NULL) {
        do {
            tail = node;
            node = tail->next;
        } while (node != NULL);
    }
    if (tail != NULL) {
        tail->next = block;
        block->prev = tail;
    }
}
