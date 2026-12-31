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

s32 evict_model_cache_entry();
extern u16 gModelCacheEntries;

/**
 * Walks all 500 model-cache entries in gModelCacheEntries (0x28 bytes apart) and evicts every entry
 * whose flag word has bit 0 set, passing its index to evict_model_cache_entry.
 */
void evict_flagged_model_cache_entries(void) {
    char *entry;
    u32 index;

    index = 0;
    entry = &gModelCacheEntries;
    do {
        if (*(u16 *)entry & 1) {
            evict_model_cache_entry(index & 0xFFFF);
        }
        index += 1;
        entry += 0x28;
    } while (index < 0x1F4U);
}

