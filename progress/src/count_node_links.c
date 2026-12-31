static __inline__ int __repair_inline(s32 a, s32 b) { return a < b; }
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

extern s32 gNodes;

/**
 * Counts how many of path node nodeIndex's four links (gNodes[nodeIndex].link[0..3], at +0x24..) are
 * not -1, i.e. the node's degree. find_best_aligned_junction_node treats a node with at least 2 links
 * as a junction worth steering toward.
 */
s32 count_node_links(s32 nodeIndex) {
s32 __repair_operand;

    s32 i;
    s32 linkCount;
    void *linkPtr;

    linkCount = 0;
    i = 0;
    __repair_operand = gNodes;
    linkPtr = (void *)((nodeIndex * 0x34) + __repair_operand);
    do {
        if (M2C_FIELD(linkPtr, s32 *, 0x24) != -1) {
            linkCount += 1;
        }
        i += 1;
        linkPtr += 4;
    } while (__repair_inline(i, 4));
    return linkCount;
}
