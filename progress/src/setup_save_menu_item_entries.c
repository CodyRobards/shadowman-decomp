typedef struct { int pad[2]; char *p; } S;
extern void clear_save_menu_item_names(int *, char *);
extern S *D_8007DB68;
extern char gSaveMenuState[];
extern int gSaveMenuItemTable[];

/**
 * Sets up one variant of the save menu's item table (dispatched through a table; sibling of
 * setup_save_menu_item_table and setup_save_menu_screen_item_table): fills gSaveMenuItemTable slots 0-8 with pointers into
 * the save-data block at D_8007DB68->p+0x168..+0x2D0, slot 15 with the +0x2F8 entry and slot 16 with
 * NULL, sets the gSaveMenuState bytes at +0x3ED..+0x3F4 (9, 7, 5 at +0x3ED/+0x3EE/+0x3EF, 1 at +0x3F1,
 * 0 at +0x3F2/+0x3F3, 2 at +0x3F4), then calls clear_save_menu_item_names with the table and the last
 * entry pointer. The pointer-to-int casts are kept verbatim: the table is int[] for the matched build.
 */
void setup_save_menu_item_entries(void) {
    char *lastItemPtr;
    gSaveMenuItemTable[0] = (int)(D_8007DB68->p + 0x168);
    gSaveMenuItemTable[1] = (int)(D_8007DB68->p + 0x190);
    gSaveMenuItemTable[2] = (int)(D_8007DB68->p + 0x1B8);
    gSaveMenuItemTable[3] = (int)(D_8007DB68->p + 0x208);
    gSaveMenuItemTable[4] = (int)(D_8007DB68->p + 0x230);
    gSaveMenuItemTable[5] = (int)(D_8007DB68->p + 0x258);
    gSaveMenuItemTable[6] = (int)(D_8007DB68->p + 0x280);
    gSaveMenuItemTable[7] = (int)(D_8007DB68->p + 0x2A8);
    gSaveMenuItemTable[8] = (int)(D_8007DB68->p + 0x2D0);
    lastItemPtr = D_8007DB68->p + 0x2F8;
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

