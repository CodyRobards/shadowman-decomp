typedef struct { int pad[2]; char *saveDataBase; } S;
extern void clear_save_menu_item_names(int *, char *);
extern S *D_8007DB68;
extern char gSaveMenuState[];
extern int gSaveMenuItemTable[];

/**
 * Sets up one variant of the save menu's screen/item table (dispatched
 * through a table; sibling of setup_save_menu_item_entries and
 * setup_save_menu_item_table). Fills gSaveMenuItemTable slots 0-5 with
 * pointers into the save-data block at D_8007DB68->saveDataBase
 * (+0x3E8 twice, +0x4D8, +0x460, +0x488, +0x4B0), slots 6-8 with the
 * +0x280/+0x2A8/+0x2D0 entries, slot 15 with the +0x500 entry and slot 16
 * with NULL. Then sets the gSaveMenuState bytes at +0x3ED..+0x3F4
 * (9, 7, 5 at +0x3ED/+0x3EE/+0x3EF, 1 at +0x3F1, 0 at +0x3F2/+0x3F3,
 * 2 at +0x3F4) and calls clear_save_menu_item_names with the table and
 * the last entry pointer. The pointer-to-int casts are kept verbatim:
 * the table is int[] for the matched build.
 */
void setup_save_menu_screen_item_table(void) {
    char *lastItemPtr;
    gSaveMenuItemTable[0] = (int)(D_8007DB68->saveDataBase + 0x3E8);
    gSaveMenuItemTable[1] = (int)(D_8007DB68->saveDataBase + 0x3E8);
    gSaveMenuItemTable[2] = (int)(D_8007DB68->saveDataBase + 0x4D8);
    gSaveMenuItemTable[3] = (int)(D_8007DB68->saveDataBase + 0x460);
    gSaveMenuItemTable[4] = (int)(D_8007DB68->saveDataBase + 0x488);
    gSaveMenuItemTable[5] = (int)(D_8007DB68->saveDataBase + 0x4B0);
    gSaveMenuItemTable[6] = (int)(D_8007DB68->saveDataBase + 0x280);
    gSaveMenuItemTable[7] = (int)(D_8007DB68->saveDataBase + 0x2A8);
    gSaveMenuItemTable[8] = (int)(D_8007DB68->saveDataBase + 0x2D0);
    lastItemPtr = D_8007DB68->saveDataBase + 0x500;
    gSaveMenuItemTable[15] = (int)lastItemPtr;
    gSaveMenuItemTable[16] = 0;
    gSaveMenuState[0x3F4] = 2;
    gSaveMenuState[0x3F1] = 1;
    gSaveMenuState[0x3ED] = 9;
    gSaveMenuState[0x3EE] = 7;
    gSaveMenuState[0x3F2] = 0;
    gSaveMenuState[0x3F3] = 0;
    gSaveMenuState[0x3EF] = 5;
    clear_save_menu_item_names(gSaveMenuItemTable, lastItemPtr);
}
