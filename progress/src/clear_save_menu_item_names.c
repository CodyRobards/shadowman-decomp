extern u8 gEffectState[];
extern s8 gSaveMenuActive;
extern s32 gSaveMenuMode;
extern u8 gSaveMenuItemIndex;
extern s32 gSaveMenuList;
void *get_menu_item();
s32 set_mem();
s32 begin_save_pak_scan();
s32 str_len();

/**
 * Walks the save menu item list starting at get_menu_item(gSaveMenuList, gSaveMenuItemIndex),
 * following the next-item pointer at +0x34. For each item it zeroes its name string (slot
 * gEffectState[0x8E]) for the string's length. Afterwards starts a pak scan, marks the save menu
 * inactive, and sets the save menu mode to 3.
 */
void clear_save_menu_item_names(void) {
char *__repair_addr;

    s32 *item;
    s32 nameLength;

    item = get_menu_item(gSaveMenuList, gSaveMenuItemIndex);
    while (item != 0) {
__repair_addr = (char *)((u8 *)item + gEffectState[0x8E] * 4);

        nameLength = str_len(*(s32 *)(__repair_addr));
        set_mem(*(s32 *)((u8 *)item + (gEffectState[0x8E] << 2)), 0, nameLength);
        item = (s32 *)item[0x34 / 4];
    }
    begin_save_pak_scan(0);
    gSaveMenuActive = 0;
    gSaveMenuMode = 3;
}

