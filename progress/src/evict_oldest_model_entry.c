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
/* machine draft (m2c) for gcc-2.7.2-kmc -G0 -mips3 -mgp32 -mfp32 -O2, tried by autopilot */

s32 evict_model_cache_entry();
extern s32 gFrameCounter;
extern char gModelCacheEntries[];

/* One slot of the 500-entry model cache (0x28 bytes): flags bit 0 marks the
 * model loaded, time is the frame it was last used. */
typedef struct {
    u16 flags;
    u16 pad0;
    u32 time;
    s32 *data;
    char pad[0x1C];
} ModelCacheEntry;

/**
 * Scans the model cache for the least recently used loaded entry whose
 * last-used frame is older than the current frame minus 3. If one is
 * found, evicts it and returns 1; otherwise returns 0. Callers use this
 * to free a slot when loading a model fails for lack of space. The
 * parameters are unused by the target code (callers pass none).
 */
s32 evict_oldest_model_entry(s32 arg0, u32 arg1) {
    ModelCacheEntry *entry;
    s32 foundIndex;
    u32 entryTime;
    u32 entryIndex;
    u32 oldestTime;

    foundIndex = 0xFFFF;
    entryIndex = 0;
    entryTime = arg1;
    oldestTime = gFrameCounter - 3;
    entry = (ModelCacheEntry *)gModelCacheEntries;
    do {
        if (entry->flags & 1) {
            entryTime = entry->time;
            if (entryTime < oldestTime) {
                oldestTime = entryTime;
                foundIndex = entryIndex;
            }
        }
        entryIndex += 1;
        entry += 1;
    } while (entryIndex < 0x1F4U);
    if ((foundIndex & 0xFFFF) != 0xFFFF) {
        evict_model_cache_entry(foundIndex & 0xFFFF, entryTime, (s32)entry, entryIndex);
        return 1;
    }
    return 0;
}
