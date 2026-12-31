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

extern void *gHeapBlockHead;

/**
 * Walks the used heap-block list from gHeapBlockHead (linked by usedNext at +0) and sums each block's
 * size (the low 24 bits of the word at +0xC, above the state byte), returning the total used heap
 * bytes. Only the main loop's debug overlay calls it, displaying the total >>10 next to the used-block
 * count.
 */
s32 sum_used_heap_block_sizes(void) {
    s32 blockSize;
    s32 totalSize;
    void *block;

    block = gHeapBlockHead;
    totalSize = 0;
    if (block != NULL) {
        do {
            blockSize = M2C_FIELD(block, s32 *, 0xC);
            block = M2C_FIELD(block, void **, 0);
            totalSize += blockSize & 0xFFFFFF;
        } while (block != NULL);
    }
    return totalSize;
}

