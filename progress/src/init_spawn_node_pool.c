#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK; typedef s8 M2C_UNK8; typedef s16 M2C_UNK16; typedef s32 M2C_UNK32;
#define M2C_FIELD(expr,type_ptr,offset) (*(type_ptr)((s8*)(expr)+(offset)))
#define M2C_BITWISE(type,expr) ((type)(expr))
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif
void **mem_block_alloc_zeroed(M2C_UNK,M2C_UNK,M2C_UNK); extern void **gSpawnNodePoolBase; extern s32 gCappedEffectCount; extern void **gFreeSpawnNodes; extern s32 gActiveSpawnNodes;

/**
 * Initialises the spawn-node pool used by the effect spawners (called from
 * init_effect_pools_and_colors): zeroes the active-node and capped-effect
 * counts, allocates 0x1E78 bytes (50 nodes of 0x9C bytes) and threads them
 * into the free list headed by gFreeSpawnNodes by storing each node's
 * successor pointer in its first word, with a zero word terminating the
 * list after the 49th node. gSpawnNodePoolBase keeps the pool start.
 */
void init_spawn_node_pool(void) {
    s32 index, nextOffset;
    void **poolBase, *node, *pool;
    gActiveSpawnNodes = 0;
    gCappedEffectCount = 0;
    pool = mem_block_alloc_zeroed(0x1E78, 2, 0);
    index = 0;
    node = pool;
    poolBase = node;
    nextOffset = 0x9C;
    gSpawnNodePoolBase = node;
    gFreeSpawnNodes = node;
__repair_rows: {
        *(s32 *)node = (uintptr_t)poolBase + nextOffset;
        node = (void **)((uintptr_t)node + 156);
        index++;
        nextOffset += 0x9C;
    }
    if (index < 49) {
        do { goto __repair_rows; } while (0);
    }
    *((s32 *)((uintptr_t)gSpawnNodePoolBase + index * 156)) = 0;
}
