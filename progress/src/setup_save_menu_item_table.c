typedef struct { int pad[2]; char *saveDataBase; } S;
extern void clear_save_menu_item_names(int *, int, char *);
extern S *D_8007DB68;
extern char gSaveMenuState[];
extern int gSaveMenuItemTable[];

/**
 * Sets up the save-game menu's item table and clears its item names
 * (dispatched through a table; no direct callers found). Fills
 * gSaveMenuItemTable with pointers into the save-data block reached via
 * D_8007DB68->saveDataBase: seven regular slot entries spaced 0x28 bytes
 * (+0x168..+0x280 in slots 0-6), four special entries in slots 12-15
 * (+0x320, +0x370, +0x348 and +0x398, in that assignment order), and a NULL
 * terminator in slot 16. Then sets the gSaveMenuState bytes at
 * +0x3ED..+0x3F4 to 3, 7, 3, (skip +0x3F0), 0, 0, 1, 2 and calls
 * clear_save_menu_item_names with the table, mode 3 and the +0x398 entry.
 * The pointer-to-int casts for the table entries are kept verbatim: the
 * table is int[] for the matched build.
 */
void setup_save_menu_item_table(void) {
    char *lastItemPtr;
    int three = 3;
    gSaveMenuItemTable[0] = (int)(D_8007DB68->saveDataBase + 0x168);
    gSaveMenuItemTable[1] = (int)(D_8007DB68->saveDataBase + 0x190);
    gSaveMenuItemTable[2] = (int)(D_8007DB68->saveDataBase + 0x1B8);
    gSaveMenuItemTable[3] = (int)(D_8007DB68->saveDataBase + 0x208);
    gSaveMenuItemTable[4] = (int)(D_8007DB68->saveDataBase + 0x230);
    gSaveMenuItemTable[5] = (int)(D_8007DB68->saveDataBase + 0x258);
    gSaveMenuItemTable[6] = (int)(D_8007DB68->saveDataBase + 0x280);
    gSaveMenuItemTable[12] = (int)(D_8007DB68->saveDataBase + 0x320);
    gSaveMenuItemTable[13] = (int)(D_8007DB68->saveDataBase + 0x370);
    gSaveMenuItemTable[14] = (int)(D_8007DB68->saveDataBase + 0x348);
    lastItemPtr = D_8007DB68->saveDataBase + 0x398;
    gSaveMenuItemTable[15] = (int)lastItemPtr;
    gSaveMenuItemTable[16] = 0;
    gSaveMenuState[0x3F3] = 1;
    gSaveMenuState[0x3F4] = 2;
    gSaveMenuState[0x3F1] = 0;
    gSaveMenuState[0x3F2] = 0;
    gSaveMenuState[0x3ED] = three;
    gSaveMenuState[0x3EE] = 7;
    gSaveMenuState[0x3EF] = three;
    clear_save_menu_item_names(gSaveMenuItemTable, three, lastItemPtr);
}
