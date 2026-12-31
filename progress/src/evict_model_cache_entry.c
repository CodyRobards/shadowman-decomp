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

void free_heap_blocks_for_key(s32 key);
void clear_model_cache_entry_refs(ModelCacheEntry *entry);
extern ModelCacheEntry gModelCacheEntries[];

/**
 * Evicts the model-cache entry at the given index (only the low 16 bits
 * of the argument are used): if the entry is occupied (flags bit 0), its
 * low two flag bits are cleared, the heap blocks allocated under its
 * first reference's key are freed, and its eight reference slots are
 * cleared. Entries are 0x28 bytes: flags at +0, an untouched word at +4,
 * and the eight reference pointers at +8..+0x24.
 */
void evict_model_cache_entry(s32 entryIndex) {
    char *entriesBase;
    u16 flags;
    ModelCacheEntry *entry;

    entriesBase = (char *)gModelCacheEntries;
    entry = (ModelCacheEntry *)(((entryIndex & 0xFFFF) * 0x28) + entriesBase);
    flags = entry->flags;
    if (flags & 1) {
        entry->flags = (u16)(flags & 0xFFFC);
        free_heap_blocks_for_key(*entry->refs[0]);
        clear_model_cache_entry_refs(entry);
    }
}
