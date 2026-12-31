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

s32 unlink_heap_block_by_id();                                /* extern */
M2C_UNK coalesce_heap_blocks();                            /* extern */

/**
 * Free a heap block by id: for a nonzero blockId, unlink that block from the allocated list onto the
 * free list (unlink_heap_block_by_id, which receives the id in $a0) and, on success, coalesce
 * neighbouring free blocks; returns 0 on success and -1 for id 0 or when no block has that id.
 */
s32 mem_block_free(s32 blockId) {
    if (blockId != 0) {
        if (unlink_heap_block_by_id() != -1) {
            coalesce_heap_blocks();
            return 0;
        }
        /* Duplicate return node #4. Try simplifying control flow for better match */
        return -1;
    }
    return -1;
}

