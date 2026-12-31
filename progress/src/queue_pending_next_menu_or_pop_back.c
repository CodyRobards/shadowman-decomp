extern s32 gPendingNextMenuPage;
void queue_next_menu_if_not_transitioning();
void request_menu_stack_pop_or_finish();

/**
 * Menu table callback: if a next menu page is pending (gPendingNextMenuPage nonzero), queues it as the
 * menu state's pending next menu via queue_next_menu_if_not_transitioning; otherwise requests a
 * menu-stack pop, or finishes the menu if the stack is empty. Its menuState argument falls through in
 * $a0 to request_menu_stack_pop_or_finish in the else branch.
 */
void queue_pending_next_menu_or_pop_back(s32 menuState) {
    s32 pendingNextMenuPage = gPendingNextMenuPage;
    if (pendingNextMenuPage != 0) {
        queue_next_menu_if_not_transitioning(menuState, pendingNextMenuPage);
    } else {
        request_menu_stack_pop_or_finish();
    }
}

