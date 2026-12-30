extern s32 clear_save_menu_item_names(s32 *);
extern s32 gMenuAssetRoot;
extern s32 gSaveMenuState;
extern s32 gSaveMenuItemTable[];

void func_8022855C(void) {
    s32 *p = (s32 *)gMenuAssetRoot;
    u8 *base;
    s32 q;
    gSaveMenuItemTable[0] = p[2] + 0xF0;
    gSaveMenuItemTable[1] = p[2] + 0x118;
    gSaveMenuItemTable[2] = p[2] + 0x140;
    gSaveMenuItemTable[3] = p[2] + 0x190;
    gSaveMenuItemTable[4] = p[2] + 0x1B8;
    gSaveMenuItemTable[5] = p[2] + 0x1E0;
    gSaveMenuItemTable[6] = p[2] + 0x208;
    gSaveMenuItemTable[12] = p[2] + 0x320;
    gSaveMenuItemTable[13] = p[2] + 0x370;
    gSaveMenuItemTable[14] = p[2] + 0x348;
    gSaveMenuItemTable[15] = p[2] + 0x398;
    base = (u8 *)&gSaveMenuState;
    q = p[2];
    base[0x3F3] = 1;
    base[0x3F4] = 2;
    base[0x3F1] = 0;
    base[0x3F2] = 0;
    base[0x3ED] = 3;
    base[0x3EE] = 7;
    base[0x3EF] = 3;
    gSaveMenuItemTable[16] = q + 0x3C0;
    clear_save_menu_item_names(gSaveMenuItemTable);
}
