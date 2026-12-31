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

s32 *alloc_zeroed_block(M2C_UNK, M2C_UNK, M2C_UNK);      /* extern */

/**
 * Allocates the effect's 0x1C0-byte ring-effect data block with alloc_zeroed_block, stores it at
 * effect+0x20, and clears its first word when the allocation succeeds. update_effect_nodes calls this
 * lazily, only while that pointer is still null.
 */
void allocate_ring_effect_data(void *effect) {
    s32 *ringData;

    ringData = alloc_zeroed_block(0x1C0, 2, 0);
    M2C_FIELD(effect, s32 **, 0x20) = ringData;
    if (ringData != NULL) {
        *ringData = 0;
    }
}

