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
s32 mem_block_alloc_aligned();
s32 set_mem();

/**
 * Allocates a zeroed heap block of size bytes aligned to 1<<alignShift (the third argument is passed
 * through to mem_block_alloc_aligned, which ignores it, with flags 0) and returns its address; a size of
 * 0 returns 0 without allocating.
 */
s32 alloc_zeroed_block(s32 size, s32 alignShift, s32 unused) {
    s32 block;

    if (size == 0) {
        return 0;
    }
    block = mem_block_alloc_aligned(size, alignShift, unused, 0);
    set_mem(block, 0, size);
    return block;
}
