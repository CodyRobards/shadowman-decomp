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

M2C_UNK set_mem(M2C_UNK *, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK reset_menu_entry_flags_and_cursor();                            /* extern */
M2C_UNK init_level_gauge_values();                            /* extern */
extern M2C_UNK entryStats;
extern M2C_UNK gEntryTotals;
extern s8 gAreaId;
extern M2C_UNK gCollectedEntryFlags;
extern s16 gSpawnRecordTable;

/**
 * Resets entry/menu progress for a fresh start: resets menu entry flags and cursor, zeroes
 * gEntryTotals, clears the high byte of each of the 16 entryStats counters, zeroes the collected-entry
 * flags, sets the current area id to -1 and the spawn record table selector to 1, and reinitialises
 * the level gauges when reset_gauges is nonzero.
 */
void clear_entry_totals(s32 reset_gauges) {
    M2C_UNK *stats_base;
    s32 remaining;
    void *stat_byte;

    reset_menu_entry_flags_and_cursor();
    set_mem(&gEntryTotals, 0, 0x34);
    remaining = 0xF;
    stats_base = &entryStats;
    stat_byte = (void *) ((0x1E) + (s32) stats_base);
    do {
        M2C_FIELD(stat_byte, s8 *, 1) = 0;
        remaining -= 1;
        stat_byte -= 2;
    } while (remaining >= 0);
    set_mem(&gCollectedEntryFlags, 0, 0x11);
    gAreaId = -1;
    if (reset_gauges != 0) {
        init_level_gauge_values();
    }
    gSpawnRecordTable = 1;
}

