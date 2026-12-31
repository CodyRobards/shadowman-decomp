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

/* Node of a doubly-linked list: next at +0, prev at +4 (the libaudio
 * queue/list nodes this unlinks). */
typedef struct AlListNode {
    struct AlListNode *next;
    struct AlListNode *prev;
} AlListNode;

/**
 * Unlinks node from its doubly-linked list: its next node's prev is
 * pointed back at node's prev, and its prev node's next is pointed
 * forward at node's next. Either neighbour may be NULL (list ends).
 * Used all over the audio library for event queues, DMA buffers and
 * voices.
 */
void alUnlink(AlListNode *node) {
    AlListNode *next;
    AlListNode *prev;

    next = node->next;
    if (next != NULL) {
        next->prev = node->prev;
    }
    prev = node->prev;
    if (prev != NULL) {
        prev->next = node->next;
    }
}
