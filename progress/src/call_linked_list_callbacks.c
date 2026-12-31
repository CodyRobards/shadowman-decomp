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
 * Walks the singly linked list headed by *listHead (next pointer at +0x00)
 * and calls each node's callback at +0x10 with the node itself, skipping
 * nodes whose callback is NULL. The next pointer is read before the
 * callback runs, so a callback may safely unlink its own node. Used to
 * tick the level, model and actor lists each frame phase.
 */
void call_linked_list_callbacks(void **listHead) {
    M2C_UNK (*callback)(void *);
    void *nextNode;
    void *node;

    node = *listHead;
    if (node != NULL) {
        do {
            callback = M2C_FIELD(node, M2C_UNK (**)(void *), 0x10);
            nextNode = M2C_FIELD(node, void **, 0);
            if (callback != NULL) {
                callback(node);
            }
            node = nextNode;
        } while (node != NULL);
    }
}
