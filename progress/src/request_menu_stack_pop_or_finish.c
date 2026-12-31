void mark_object_finished(void *menuState);

/**
 * Requests leaving the current menu: if the menu stack depth (s16 at +0x34) is nonzero, sets flags
 * at +0x36 |= 0x84 so the menu state machine pops back to the previous menu; otherwise marks the menu
 * finished (flags |= 0x81 via mark_object_finished), fading it out.
 */
void request_menu_stack_pop_or_finish(short *menuState) {
    if (menuState[0x34/2] > 0) {
        menuState[0x36/2] |= 0x84;
    } else {
        mark_object_finished(menuState);
    }
}
