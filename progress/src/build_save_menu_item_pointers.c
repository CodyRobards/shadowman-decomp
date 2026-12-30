extern void *gMenuAssetRoot;
extern s32 gSaveMenuItemTable[];
extern u8 gSaveMenuState[];
void clear_save_menu_item_names(s32 *, s32);

/**
 * Sets up the save menu's item pointers: fills gSaveMenuItemTable with addresses inside the menu asset
 * (the pointer at gMenuAssetRoot+8 plus fixed offsets 0xF0..0x3C0; entries 12-14 stay unset), writes
 * the save-menu state bytes at +0x3ED..0x3F4, then calls clear_save_menu_item_names(itemTable,
 * lastItem) to blank the item names and start the pak scan.
 */
void build_save_menu_item_pointers(void) {
    s32 lastItem;
    u8 *assetRoot;
    u8 *saveState;
    s32 *itemTable;
    s32 firstItem;

    assetRoot = gMenuAssetRoot;
    firstItem = *(s32 *)(assetRoot + 8) + 0xF0;
    itemTable = gSaveMenuItemTable;
    itemTable[0] = firstItem;
    saveState = gSaveMenuState;
    itemTable[1] = *(s32 *)(assetRoot + 8) + 0x118;
    itemTable[2] = *(s32 *)(assetRoot + 8) + 0x140;
    itemTable[3] = *(s32 *)(assetRoot + 8) + 0x190;
    itemTable[4] = *(s32 *)(assetRoot + 8) + 0x1B8;
    itemTable[5] = *(s32 *)(assetRoot + 8) + 0x1E0;
    itemTable[6] = *(s32 *)(assetRoot + 8) + 0x208;
    itemTable[7] = *(s32 *)(assetRoot + 8) + 0x230;
    itemTable[8] = *(s32 *)(assetRoot + 8) + 0x258;
    itemTable[9] = *(s32 *)(assetRoot + 8) + 0x280;
    itemTable[11] = *(s32 *)(assetRoot + 8) + 0x2A8;
    itemTable[10] = *(s32 *)(assetRoot + 8) + 0x2D0;
    itemTable[15] = *(s32 *)(assetRoot + 8) + 0x2F8;
    lastItem = *(s32 *)(assetRoot + 8) + 0x3C0;
    saveState[0x3F2] = 1;
    saveState[0x3F1] = 2;
    saveState[0x3F4] = 3;
    saveState[0x3F3] = 0;
    itemTable[16] = lastItem;
    saveState[0x3ED] = 0xA;
    saveState[0x3EE] = 7;
    saveState[0x3EF] = 5;
    clear_save_menu_item_names(itemTable, lastItem);
}
