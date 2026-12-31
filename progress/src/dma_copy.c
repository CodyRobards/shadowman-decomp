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

M2C_UNK dma_transfer_and_wait(s32, M2C_UNK, M2C_UNK);       /* extern */
M2C_UNK osWritebackDCacheAll();                     /* extern */

/**
 * Synchronously DMA size bytes from romAddress to the RAM buffer ramBuffer: flush the whole data cache
 * before the transfer and again after it completes, so the copy does not read stale cached data and
 * later reads see the new contents.
 */
void dma_copy(s32 romAddress, M2C_UNK ramBuffer, M2C_UNK size) {
    osWritebackDCacheAll();
    dma_transfer_and_wait(romAddress, ramBuffer, size);
    osWritebackDCacheAll();
}

