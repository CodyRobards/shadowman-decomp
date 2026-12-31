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

extern s32 gHeapBlockTable;
extern s32 gHeapBlockData;
extern s32 D_80059898;

/**
 * Resets the block-heap state used by init_block_heap: clears gHeapBlockTable, gHeapBlockData and the
 * following state word D_80059898 (also used by heap_allocate_blocks; its exact role was not verified
 * here, so its generated name is kept).
 */
void clear_block_heap_state(void) {
    gHeapBlockTable = 0;
    gHeapBlockData = 0;
    D_80059898 = 0;
}

