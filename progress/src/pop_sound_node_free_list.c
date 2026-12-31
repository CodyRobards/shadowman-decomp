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

M2C_UNK set_mem(void *, M2C_UNK, M2C_UNK);    /* extern */
extern void *gEffectNodeFreeList;

/**
 * Pops the head sound node (SndNode, 0x30 bytes) off gEffectNodeFreeList: advances the list head to
 * the node's next pointer (+0x28), zeroes the node with set_mem, and returns it for reuse. Called by
 * manage_actor_sound_node when an actor needs a new sound node.
 */
s32 pop_sound_node_free_list(void) {
    void **freeListHead;
    void *nodeForClear;
    void *node;

    freeListHead = &gEffectNodeFreeList;
    node = (*freeListHead);
    nodeForClear = node;
    (*freeListHead) = M2C_FIELD(node, void **, 0x28);
    set_mem(nodeForClear, 0, 0x30);
    return (s32) node;
}

