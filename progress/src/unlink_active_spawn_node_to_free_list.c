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

extern void *gFreeSpawnNodes;
extern void *gActiveSpawnNodes;

/**
 * Unlinks a spawn/effect node from the active spawn list and pushes it onto the free spawn list. The
 * node links are next at +0 and prev at +4 (NULL prev at the active head, which updates
 * gActiveSpawnNodes; otherwise prev's next is spliced to this node's next, and the next node's prev is
 * spliced back). Bit 0 of the flags byte at +0x50 is cleared, and the +0 word is then reused as the
 * free-list next link.
 */
void unlink_active_spawn_node_to_free_list(void *node) {
    void **prevNode;
    void *nextNode;
    void *oldFreeHead;

    prevNode = M2C_FIELD(node, void ***, 4);
    M2C_FIELD(node, u8 *, 0x50) = (u8) (M2C_FIELD(node, u8 *, 0x50) & 0xFE);
    if (prevNode == NULL) {
        gActiveSpawnNodes = M2C_FIELD(node, void **, 0);
    } else {
        *prevNode = M2C_FIELD(node, void **, 0);
    }
    nextNode = M2C_FIELD(node, void **, 0);
    if (nextNode != NULL) {
        M2C_FIELD(nextNode, void ***, 4) = (void **) M2C_FIELD(node, void ***, 4);
    }
    oldFreeHead = gFreeSpawnNodes;
    gFreeSpawnNodes = node;
    M2C_FIELD(node, void **, 0) = oldFreeHead;
}

