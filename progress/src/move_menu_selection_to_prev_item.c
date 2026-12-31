typedef struct N {
    u8 pad[0x1E];
    u16 flags;
    u8 pad2[0x14];
    struct N *next;
} N;
typedef struct H {
    u32 pad;
    N *first;
} H;
extern u8 gButtonCodeToggleFlags;

/**
 * Moves the menu selection to the previous item: if the current item has flag 0x40 the selection
 * stays, otherwise it follows the item's next link (+0x34), wrapping from the end of the list back to
 * the head item (menu->first). Items with flag 0x100 are skipped unless gButtonCodeToggleFlags is set.
 * Called by update_and_draw_menu when the up/prev pad button is pressed.
 */
N *move_menu_selection_to_prev_item(H *menu, N *currentItem) {
    for (;;) {
        if (currentItem->flags & 0x40) {
            return currentItem;
        }
        currentItem = currentItem->next;
        if (currentItem == NULL) {
            currentItem = menu->first;
        }
        if (!(currentItem->flags & 0x100) || gButtonCodeToggleFlags != 0) {
            return currentItem;
        }
    }
}

