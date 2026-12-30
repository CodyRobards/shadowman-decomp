extern void *gMenuAssetRoot;
extern s32 gSaveMenuItemTable[];
extern u8 gSaveMenuState[];
extern s32 clear_save_menu_item_names(s32 *);

/**
 * Sets up one variant of the save menu's item pointers: fills entries 0-6 and
 * 12-16 of gSaveMenuItemTable with addresses inside the menu asset (the word
 * at gMenuAssetRoot+8 plus fixed offsets 0xF0..0x3C0; entries 7-11 stay
 * unset), writes the save-menu state bytes at +0x3ED..0x3F4, then calls
 * clear_save_menu_item_names to blank the item names and start the pak scan.
 * Sibling of build_save_menu_item_pointers, which fills entries 7-11 instead.
 */
void build_save_menu_item_pointers_sparse(void) {
    s32 *assetRoot = gMenuAssetRoot;
    u8 *saveState;
    s32 itemBase;
    gSaveMenuItemTable[0] = assetRoot[2] + 0xF0;
    gSaveMenuItemTable[1] = assetRoot[2] + 0x118;
    gSaveMenuItemTable[2] = assetRoot[2] + 0x140;
    gSaveMenuItemTable[3] = assetRoot[2] + 0x190;
    gSaveMenuItemTable[4] = assetRoot[2] + 0x1B8;
    gSaveMenuItemTable[5] = assetRoot[2] + 0x1E0;
    gSaveMenuItemTable[6] = assetRoot[2] + 0x208;
    gSaveMenuItemTable[12] = assetRoot[2] + 0x320;
    gSaveMenuItemTable[13] = assetRoot[2] + 0x370;
    gSaveMenuItemTable[14] = assetRoot[2] + 0x348;
    gSaveMenuItemTable[15] = assetRoot[2] + 0x398;
    saveState = gSaveMenuState;
    itemBase = assetRoot[2];
    saveState[0x3F3] = 1;
    saveState[0x3F4] = 2;
    saveState[0x3F1] = 0;
    saveState[0x3F2] = 0;
    saveState[0x3ED] = 3;
    saveState[0x3EE] = 7;
    saveState[0x3EF] = 3;
    gSaveMenuItemTable[16] = itemBase + 0x3C0;
    clear_save_menu_item_names(gSaveMenuItemTable);
}
