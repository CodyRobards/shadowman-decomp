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

/* One 0x9C-byte spawn node from the pool built by init_spawn_node_pool
 * (50 nodes threaded through gFreeSpawnNodes by their first word). */
typedef struct FreeSpawnNode {
    struct FreeSpawnNode *next;
    u8 pad04[0x98];
} FreeSpawnNode;

void *set_mem(void *addr, s32 value, s32 count);
extern FreeSpawnNode *gFreeSpawnNodes;

/**
 * Pops the head node off the free spawn-node list (the node at
 * gFreeSpawnNodes, whose first word links to the next free node),
 * zeroes all 0x9C bytes of the popped node, and returns it ready for
 * reuse as a spawn/effect instance. This is the out-of-line form of
 * the pop spawn_effect_at inlines; the caller must have ensured the
 * free list is not empty.
 */
FreeSpawnNode *pop_free_spawn_node(void) {
    FreeSpawnNode *node;

    node = gFreeSpawnNodes;
    gFreeSpawnNodes = node->next;
    set_mem(node, 0, 0x9C);
    return node;
}
