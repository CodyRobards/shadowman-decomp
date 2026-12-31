typedef struct SaveMenuList SaveMenuList;
typedef struct SaveMenuItem SaveMenuItem;
struct SaveMenuList {
    s32 pad[2];
    SaveMenuItem *selected;
};
typedef struct {
    u8 pad00[0x28];
    SaveMenuList *menu;
} SaveMenuOwner;
/* Save/load menu state (gSaveMenuState): mode at +0x3E4, then the
 * first/start/tail/skip byte fields at +0x3EC..+0x3EF that position
 * the slot rows in the menu item list. */
typedef struct {
    u8 pad00[0x3E4];
    s32 mode;
    u8 pad3E8[4];
    u8 first;
    u8 start;
    u8 tail;
    u8 skip;
} SaveMenuModeState;
SaveMenuItem *get_menu_item(SaveMenuList *, s32);
extern SaveMenuModeState gSaveMenuState;

/**
 * Switches the save menu to the given mode (stored at gSaveMenuState
 * +0x3E4): the menu's selected item becomes the item at index start,
 * offset by skip when the first-row flag is set (so the selection
 * lands on the first save-slot row below the option rows).
 */
void set_menu_mode(SaveMenuOwner *owner, s32 mode) {
    s32 itemIndex;

    itemIndex = gSaveMenuState.start;
    gSaveMenuState.mode = mode;
    if (gSaveMenuState.first != 0) {
        itemIndex += gSaveMenuState.skip;
    }
    owner->menu->selected = get_menu_item(owner->menu, itemIndex);
}
