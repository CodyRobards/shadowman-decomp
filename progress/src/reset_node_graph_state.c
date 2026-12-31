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

M2C_UNK set_mem(M2C_UNK *, M2C_UNK, M2C_UNK); /* extern */
extern M2C_UNK gNodesHeader;
extern s32 gNodeBucketEntries;
extern s32 gNodeBucketCounts;
extern s32 gNodes;
extern s32 gNodeGoalDistances;

/**
 * Resets the level node graph used for pathfinding/distances: clears the four state words
 * gNodeBucketEntries (0x80036934), gNodeBucketCounts (0x80036940), gNodes (0x80036944) and
 * gNodeGoalDistances (0x8003694C) if set, zeroes 0x14 bytes of gNodesHeader (0x80036920) via set_mem,
 * and returns 1. Callers run it before loading level nodes and again to clean up if loading or bucket
 * allocation fails.
 */
s32 reset_node_graph_state(void) {
    s32 *bucketCounts;
    s32 *goalDistances;
    s32 *nodes;
    if (gNodeBucketEntries != 0) {
        gNodeBucketEntries = 0;
    }
    nodes = &gNodes;
    if ((*nodes) != 0) {
        (*nodes) = 0;
    }
    bucketCounts = &gNodeBucketCounts;
    if ((*bucketCounts) != 0) {
        (*bucketCounts) = 0;
    }
    goalDistances = &gNodeGoalDistances;
    if ((*goalDistances) != 0) {
        (*goalDistances) = 0;
    }
    set_mem(&gNodesHeader, 0, 0x14);
    return 1;
}

