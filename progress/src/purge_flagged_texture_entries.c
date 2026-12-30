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

s32 free_texture_table_entry();
s32 compact_texture_slots_once();
extern void *gTextureTable;
extern u16 *gTextureHeapSlots;
extern u16 gTextureHeapSlotCount;

/**
 * Purges the previous level's textures before a new level's objects load (called by
 * load_level_object_records): first it marks every texture heap slot whose id has bit 0x8000 set (and
 * is not already free, 0xFFFF) as free, then it walks all 0x76C texture table entries (0x20 bytes
 * each) and, for each entry flagged (word at +4 & 3) == 2, frees the entry, compacts the texture heap
 * once, and zeroes the four words at +8.
 */
void purge_flagged_texture_entries(void) {
    char *slotCursor;
    s32 slotId;
    u32 fieldIndex;
    u32 entryIndex;
    void *tableEntry;
    void *fieldCursor;
    u16 heapSlotCount;
    u32 limit;
    u32 sentinel;

    tableEntry = gTextureTable;
    entryIndex = 0;
    heapSlotCount = gTextureHeapSlotCount;
    if (heapSlotCount != 0) {
        sentinel = 0xFFFF;
        limit = heapSlotCount;
        slotCursor = gTextureHeapSlots;
        do {
            slotId = *(u16 *)slotCursor;
            if ((slotId != sentinel) && ((slotId & 0x8000) != 0)) {
                do {*(u16 *)slotCursor = sentinel;}while(0);
            }
            entryIndex += 1;
            slotCursor += 8;
        } while (entryIndex < limit);
        entryIndex = 0;
    }
    do {
        if ((M2C_FIELD(tableEntry, s32 *, 4) & 3) == 2) {
            free_texture_table_entry(tableEntry);
            compact_texture_slots_once();
            fieldIndex = 0;
            fieldCursor = tableEntry;
            do {
                M2C_FIELD(fieldCursor, s32 *, 8) = 0;
                fieldIndex += 1;
                fieldCursor += 4;
            } while (fieldIndex < 4U);
        }
        entryIndex += 1;
        tableEntry += 0x20;
    } while (entryIndex < 0x76CU);
}

