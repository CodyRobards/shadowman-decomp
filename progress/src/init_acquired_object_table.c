/* machine draft (m2c) for gcc-2.7.2-kmc -G0 -mips3 -mgp32 -mfp32 -O2, tried by autopilot */

typedef struct { s32 object; s32 asset; s8 loadedFlag; s8 pad8; s16 assetId; } AcquiredObjectEntry;
extern AcquiredObjectEntry gAcquiredObjectTable[];
extern s32 gEffectArchive;
extern s32 gDefaultEffectArchiveEntry;
extern s8 gDefaultEffectSlotLoadedFlag;
s32 lookup_texture_entry(s32 *, s32);

/**
 * Resets the acquired-object table (77 12-byte entries at
 * gAcquiredObjectTable) by clearing every entry's loaded-flag byte at +8.
 * The special default slot 0x2F is then marked loaded and its
 * effect-archive entry 0xA5 is cached in gDefaultEffectArchiveEntry, so the
 * slot acquire_object() hands out without loading. Called by init_game_mode
 * and after flagged model-cache entries are evicted.
 */
void init_acquired_object_table(void) {
    AcquiredObjectEntry *entry;
    u32 index;

    index = 0;
    entry = gAcquiredObjectTable;
    do {
        entry->loadedFlag = 0;
        index += 1;
        entry += 1;
    } while (index < 0x4D);
    gDefaultEffectSlotLoadedFlag = 1;
    gDefaultEffectArchiveEntry = lookup_texture_entry(&gEffectArchive, 0xA5);
}
