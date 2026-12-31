typedef struct { s16 time; u8 unused2; u8 value; } TimedEntry;

extern TimedEntry gTimedEntryTable[];
extern u8 gTimedEntryIndex;
extern u8 gEntryTotals[2];
extern u8 gUseFixedEntryTotals;

/**
 * Sets the entry totals from the timed table (game mode 5, called by
 * reset_effect_state_by_game_mode). If the one-shot fixed-totals flag is
 * set, the totals become {4, 0x18} and the flag clears. Otherwise the
 * current timed entry (at gTimedEntryIndex) provides totals[0] (its time)
 * and totals[1] (its value), the index advances, and it wraps to 0 when
 * the next entry's time is negative.
 */
void set_entry_totals_from_timed_table(void) {
    s32 index;

    if (gUseFixedEntryTotals != 0) {
        gEntryTotals[0] = 4;
        gEntryTotals[1] = 0x18;
        gUseFixedEntryTotals = 0;
        return;
    }
    index = gTimedEntryIndex;
    gTimedEntryIndex = index + 1;
    gEntryTotals[0] = gTimedEntryTable[index].time;
    {
        u8 entryValue = gTimedEntryTable[(u8)index].value;
        s32 nextTime = gTimedEntryTable[gTimedEntryIndex].time;

        gEntryTotals[1] = entryValue;
        if (nextTime < 0) {
            gTimedEntryIndex = 0;
        }
    }
}
