extern u8 gButtonCodeToggleFlags;

/**
 * Resolves a menu page's current item. If the page already has a selected
 * index (-1 = none), the item is simply firstItem + index * 0x3C. Otherwise
 * it walks the item list and returns the first item that is not hidden
 * (flags & 0x100), unless a button-code toggle flag is set, in which case
 * hidden items count too; returns NULL when the list is empty or every
 * item is hidden. Callers (open_menu_screen, advance_menu_state) cache the
 * result in the page's currentItem field.
 */
ShadowmanMenuItem *resolve_current_menu_item(ShadowmanMenuPage *menuPage) {
    s8 selectedIndex = menuPage->selectedIndex;
    ShadowmanMenuItem *item;
    if (selectedIndex != -1) return (ShadowmanMenuItem *)((u8 *)menuPage->firstItem + selectedIndex * 0x3C);
    item = menuPage->firstItem;
    if (item == 0) goto done;
    for (;;) {
        if (((item->flags & 0x100) == 0) || gButtonCodeToggleFlags) return item;
        item = item->next;
        if (item == 0) break;
    }
done:
    return 0;
}
