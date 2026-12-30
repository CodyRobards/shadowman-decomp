typedef struct {
    s16 id;
    u8 pad02;
    u8 flags;
    u8 pad04[0x1C];
} MenuEntry;

extern MenuEntry gMenuEntries[];

/**
 * Counts the 30 menu-grid entries in one category whose flags byte has any of the bits in
 * 0x38 set. Category 0 counts id 0x1A entries, category 1 counts ids 0xC and 0xD, and
 * category 2 counts id 0x1E; any other category counts nothing. Callers use the result as a
 * tier index into three-entry threshold tables, or test whether it reaches 2.
 */
s32 count_menu_entries(s32 category) {
    s32 count = 0;
    s32 i;

    switch (category) {
    case 0:
        for (i = 0; i < 30; i++) {
            if (gMenuEntries[i].id == 0x1A) {
                if (gMenuEntries[i].flags & 0x38) {
                    count++;
                }
            }
        }
        return count;
    case 2:
        for (i = 0; i < 30; i++) {
            if (gMenuEntries[i].id == 0x1E) {
                if (gMenuEntries[i].flags & 0x38) {
                    count++;
                }
            }
        }
        return count;
    case 1:
        for (i = 0; i < 30; i++) {
            if (gMenuEntries[i].id == 0xC || gMenuEntries[i].id == 0xD) {
                if (gMenuEntries[i].flags & 0x38) {
                    count++;
                }
            }
        }
        break;
    }
    return count;
}
