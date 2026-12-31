typedef struct { char pad0[3]; unsigned char flags; char rest[0x20 - 4]; } Ent;
extern Ent gMenuEntries[30];
extern signed char menuEntry0Alt;
extern signed char gMenuCursorCol;
extern signed char gMenuCursorRow;
extern signed char gMenuCursorIndex;
extern signed char gRemainingInstanceCounts[];

/**
 * Resets menu state for a fresh start (called by clear_entry_totals):
 * clears bits 0x38 (the 0x08/0x10/0x20 marks) from the flags byte of all
 * 30 menu entries, zeroes the three remaining-instance counters
 * (gRemainingInstanceCounts, for entry types 20, 23 and 1), and resets
 * the menu cursor column, row and index and menuEntry0Alt to 0.
 */
void reset_menu_entry_flags_and_cursor(void) {
    int entryIndex;
    for (entryIndex = 0; entryIndex < 30; entryIndex++) {
        gMenuEntries[entryIndex].flags &= 0xC7;
    }
    for (entryIndex = 0; entryIndex < 3; entryIndex++) {
        gRemainingInstanceCounts[entryIndex] = 0;
    }
    gMenuCursorCol = 0;
    gMenuCursorRow = 0;
    gMenuCursorIndex = 0;
    menuEntry0Alt = 0;
}
