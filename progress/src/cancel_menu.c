void request_menu_stack_pop_or_finish(void *menuState);

/**
 * Handles cancelling the current menu: reads the current page's cancel
 * callback (page at menuState+0x28, callback at page+0x24) and calls it
 * if the page has one; otherwise falls back to
 * request_menu_stack_pop_or_finish, which pops back to the stacked menu
 * if there is one or finishes (fades out) the menu if the stack is empty.
 */
void cancel_menu(void *menuState) {
    void (*pageCancelFn)(void) = *(void (**)(void))(*(char **)((char *)menuState + 0x28) + 0x24);
    if (pageCancelFn != 0) {
        pageCancelFn();
    } else {
        request_menu_stack_pop_or_finish(menuState);
    }
}
