extern u8 gButtonCodeToggleFlags;

/**
 * current_menu_item_is_valid — reports whether the page's resolved current
 * item can be shown/used: a current item exists, an item is selected
 * (selectedIndex != -1), and if the item is hidden behind the button-code
 * toggle (flags bit 0x100) that toggle is on. Called by advance_menu_state
 * to decide whether to re-resolve the current item.
 */
s32 current_menu_item_is_valid(ShadowmanMenuPage *page) {
    ShadowmanMenuItem *item;

    item = page->currentItem;
    if (item == NULL) {
        return 0;
    }
    if (page->selectedIndex != -1) {
        return 0;
    }
    if (item->flags & 0x100) {
        if (gButtonCodeToggleFlags == 0) {
            return 0;
        }
    }
    return 1;
}
