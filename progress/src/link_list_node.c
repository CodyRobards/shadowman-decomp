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

/**
 * Appends `node` at the tail of a doubly-linked list. The list header is two words: word 0 is the head
 * and word 4 is the tail; each node stores its next pointer at offset 0 and its prev pointer at offset
 * 4. The new node's links are set to (NULL, old tail), the old tail (if any) points forward to it, the
 * header tail is updated, and the head is set to the node when the list was empty. Used by the TLB
 * page manager to link its page nodes and mapped-node list.
 */
void link_list_node(void *list, M2C_UNK *node) {
    M2C_UNK *oldTail;

    M2C_FIELD(node, M2C_UNK **, 0) = NULL;
    M2C_FIELD(node, M2C_UNK **, 4) = (M2C_UNK *) M2C_FIELD(list, M2C_UNK **, 4);
    oldTail = M2C_FIELD(list, M2C_UNK **, 4);
    if (oldTail != NULL) {
        *oldTail = node;
    }
    M2C_FIELD(list, M2C_UNK **, 4) = node;
    if (M2C_FIELD(list, M2C_UNK **, 0) == NULL) {
        M2C_FIELD(list, M2C_UNK **, 0) = node;
    }
}

