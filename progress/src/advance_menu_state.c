typedef struct Menu {
    u8 pad00[8];
    s32 currentItem; /* +0x08: selected menu item, stored as an integer */
    u8 pad0C[8];
    u8 flags; /* +0x14: bit 1 set means this menu is not pushed on the stack below */
} Menu;
typedef struct MenuState {
    Menu *stack[10];
    Menu *cur;
    u8 pad2C[4];
    Menu *next;
    s16 sp;
    u16 flags;
    s16 alpha;
} MenuState;
void exit_menu(MenuState *, Menu *);
void enter_menu(MenuState *, Menu *);
s32 current_menu_item_is_valid(Menu *);
s32 resolve_current_menu_item(Menu *);
extern s8 gCurrentViewChanged;
extern u16 D_80052776;

/* Makes the pending menu the current one and returns it. */
static inline Menu *advance_to_next_menu(MenuState *menuState) {
    Menu *nextMenu = menuState->next;
    menuState->cur = nextMenu;
    return nextMenu;
}

/**
 * Advances the menu state machine by one step and returns the current menu.
 * Handles the fade-in ramp (flag 0x100: alpha climbs to 0xFF, then the flag
 * clears), stopping (0x10), replacing the current menu (0x40), opening the
 * next menu while pushing the current one on the stack (0x20), closing to
 * the next menu (0x8), and the final open/pop/close requests (0x1 fade out
 * the current menu, 0x4 pop the stack, 0x2 open the next menu). Whenever a
 * new menu becomes current, its selected item is re-resolved if needed.
 */
Menu *advance_menu_state(MenuState *menuState) {
    Menu *currentMenu = menuState->cur;

    if (menuState->flags & 0x100) {
        menuState->alpha += D_80052776 * 16;
        if (menuState->alpha >= 0xFF) {
            menuState->alpha = 0xFF;
            menuState->flags &= ~0x100;
        } else {
            if (currentMenu == 0) {
                currentMenu = menuState->next;
            }
            return currentMenu;
        }
    }
    if (menuState->flags & 0x10) {
        exit_menu(menuState, currentMenu);
        menuState->flags = 0;
        return 0;
    }
    if (menuState->flags & 0x40) {
        exit_menu(menuState, currentMenu);
        currentMenu = advance_to_next_menu(menuState);
        menuState->flags &= 0xFF3F;
        if (current_menu_item_is_valid(currentMenu) == 0) {
            currentMenu->currentItem = resolve_current_menu_item(currentMenu);
        }
    } else if (menuState->flags & 0x20) {
        if (currentMenu != 0) {
            exit_menu(menuState, currentMenu);
            if (!(currentMenu->flags & 2) && !(menuState->flags & 0x200)) {
                menuState->stack[menuState->sp++] = menuState->cur;
            }
            menuState->flags &= 0xFDFF;
        }
        currentMenu = advance_to_next_menu(menuState);
        menuState->flags &= 0xFF5F;
        if (current_menu_item_is_valid(currentMenu) == 0) {
            currentMenu->currentItem = resolve_current_menu_item(currentMenu);
        }
    }
    if (menuState->flags & 8) {
        if (menuState->flags & 0x400) {
            menuState->flags = (menuState->flags | 0x880) & 0xFBFF;
            gCurrentViewChanged = 1;
        } else {
            menuState->flags &= 0xFF77;
            exit_menu(menuState, currentMenu);
            currentMenu = advance_to_next_menu(menuState);
            enter_menu(menuState, currentMenu);
            if (current_menu_item_is_valid(currentMenu) == 0) {
                currentMenu->currentItem = resolve_current_menu_item(currentMenu);
            }
            menuState->next = 0;
        }
    }
    if (menuState->flags & 1) {
        menuState->flags = (menuState->flags & 0xFFFE) | 0x190;
        menuState->next = 0;
        menuState->alpha = 0;
    } else if (menuState->flags & 4) {
        menuState->flags = (menuState->flags & 0xFFFB) | 0x1C0;
        menuState->next = menuState->stack[--menuState->sp];
        enter_menu(menuState, menuState->next);
        menuState->alpha = 0;
    } else if (menuState->flags & 2) {
        menuState->flags = (menuState->flags & 0xFFFD) | 0x1A0;
        enter_menu(menuState, menuState->next);
        menuState->alpha = 0;
    }
    return currentMenu;
}
