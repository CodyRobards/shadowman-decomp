extern struct { s16 id; char pad[0x1E]; } gMenuEntries[];
extern s8 gMenuCursorCol;
extern s8 gMenuCursorRow;
extern s8 gMenuCursorIndex;

/**
 * Positions the menu cursor on the entry whose id matches entryId: scans the 30-entry menu table, sets
 * the cursor index to the matching slot and its column/row in the 5-wide grid (index%5, index/5). If
 * no entry matches, the cursor resets to the first entry. Called by update_transition with the
 * transition type.
 */
void set_menu_cursor_to_entry_id(s16 entryId) {
    s32 entryIndex;
    for (entryIndex = 0; entryIndex < 0x1E; entryIndex++) {
        if (gMenuEntries[entryIndex].id == entryId) {
            gMenuCursorCol = entryIndex % 5;
            gMenuCursorRow = entryIndex / 5;
            gMenuCursorIndex = entryIndex;
            return;
        }
    }
    gMenuCursorIndex = 0;
    gMenuCursorRow = 0;
    gMenuCursorCol = 0;
}

