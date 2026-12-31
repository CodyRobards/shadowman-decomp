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

extern void *gFreeListHead;

/**
 * Pushes a node onto the free list: saves the current gFreeListHead, clears the node's +4 word (its
 * prevSlot link, reused as the back-link), makes the node the new free-list head, and stores the saved
 * head in the node's +0 word (its next link). Callers such as unlink_and_free_list_node use it after
 * unlinking a node from its doubly-linked list so the node can be recycled.
 */
void free_list_node(void *node) {
    void *previousHead;

    previousHead = gFreeListHead;
    M2C_FIELD(node, s32 *, 4) = 0;
    gFreeListHead = node;
    M2C_FIELD(node, void **, 0) = previousHead;
}

