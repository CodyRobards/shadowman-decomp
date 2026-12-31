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

M2C_UNK free_list_node();                            /* extern */

/* Unlink a node from its doubly-linked list and push it onto the free list.
 * The node's prevSlot points at the slot that referenced it (the list head
 * or the previous node's next field); if the node has a next node, that
 * node's prevSlot is repointed at the same slot. free_list_node then reuses
 * the node's next/prevSlot words as its free-list links. */
void unlink_and_free_list_node(ListLink *node) {
    ListLink **prevSlot;
    ListLink *next;

    prevSlot = node->prevSlot;
    if (prevSlot != NULL) {
        next = node->next;
        if (next != NULL) {
            *prevSlot = next;
            node->next->prevSlot = node->prevSlot;
        }
    }
    free_list_node(node);
}
