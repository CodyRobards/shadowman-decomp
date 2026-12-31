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

/**
 * Registers callerPtr in a model-cache entry's reference array (eight s32 slots at +8 in the 0x28-byte
 * gModelCacheEntries entry): if callerPtr is already listed, does nothing; otherwise writes it into
 * the first empty (zero) slot so cache eviction can clear that caller later. If all eight slots hold
 * other callers, the caller is not registered.
 */
void register_model_cache_ref(void *entry, s32 callerPtr) {
    s32 refPtr;
    u32 slotIndex;
    void *slotPtr;

    slotPtr = entry;
    slotIndex = 0;
loop_1:
    refPtr = M2C_FIELD(slotPtr, s32 *, 8);
    if (refPtr != callerPtr) {
        slotIndex += 1;
        if (refPtr == 0) {
            M2C_FIELD(slotPtr, s32 *, 8) = callerPtr;
            return;
        }
        slotPtr += 4;
        if (slotIndex >= 8U) {

        } else {
            goto loop_1;
        }
    }
}

