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
 * Clears the back-references of a model cache entry being evicted: for each of its 8 slots, zeroes the
 * referenced word (if any) and nulls the slot pointer.
 */
void clear_model_cache_entry_refs(void *entries) {
    s32 *refSlot;
    u32 i;
    void *entry;

    entry = entries;
    i = 0;
    __repair_rows: {
        refSlot = M2C_FIELD(entry, s32 **, 8);
        if (refSlot != NULL) {
            *refSlot = 0;
        }
        M2C_FIELD(entry, s32 **, 8) = NULL;
        i += 1;
        entry += 4;
    }
if (i < 8U) goto __repair_rows;
}

