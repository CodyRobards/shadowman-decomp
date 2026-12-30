typedef struct { int pad[2]; char *p; } S;
extern void clear_save_menu_item_names(int *, char *);
extern S *D_8007DB68;
extern char gSaveMenuState[];
extern int gSaveMenuItemTable[];

void func_802DABEC(void) {
    char *a1;
    gSaveMenuItemTable[0] = (int)(D_8007DB68->p + 0x168);
    gSaveMenuItemTable[1] = (int)(D_8007DB68->p + 0x190);
    gSaveMenuItemTable[2] = (int)(D_8007DB68->p + 0x1B8);
    gSaveMenuItemTable[3] = (int)(D_8007DB68->p + 0x208);
    gSaveMenuItemTable[4] = (int)(D_8007DB68->p + 0x230);
    gSaveMenuItemTable[5] = (int)(D_8007DB68->p + 0x258);
    gSaveMenuItemTable[6] = (int)(D_8007DB68->p + 0x280);
    gSaveMenuItemTable[7] = (int)(D_8007DB68->p + 0x2A8);
    gSaveMenuItemTable[8] = (int)(D_8007DB68->p + 0x2D0);
    a1 = D_8007DB68->p + 0x2F8;
    gSaveMenuItemTable[15] = (int)a1;
    gSaveMenuItemTable[16] = 0;
    gSaveMenuState[0x3F4] = 2;
    gSaveMenuState[0x3F1] = 1;
    gSaveMenuState[0x3ED] = 9;
    gSaveMenuState[0x3EE] = 7;
    gSaveMenuState[0x3F2] = 0;
    gSaveMenuState[0x3F3] = 0;
    gSaveMenuState[0x3EF] = 5;
    clear_save_menu_item_names(gSaveMenuItemTable, a1);
}

