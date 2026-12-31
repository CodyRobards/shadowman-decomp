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

typedef struct {
    u16 flags;
    u16 pad02;
    s32 word04;
    s32 *refs[8];
} ModelCacheEntry;

void register_model_cache_ref(ModelCacheEntry *entry, s32 *modelSlot);
extern ModelCacheEntry gModelCacheEntries[];

/**
 * Registers modelSlot with the model-cache entry at entryIndex: computes
 * &gModelCacheEntries[entryIndex] (entries are 0x28 bytes) and forwards
 * both the entry and modelSlot (the caller's model-slot address, passed
 * through in $a1) to register_model_cache_ref, which stores modelSlot in
 * the entry's first empty refs[] slot if it is not already listed.
 */
void register_model_cache_ref_by_index(s16 entryIndex, s32 *modelSlot) {
    register_model_cache_ref(&gModelCacheEntries[entryIndex], modelSlot);
}
