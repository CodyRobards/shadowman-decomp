void mark_object_finished(void *);
void cancel_menu(void *);
void begin_menu_transition(void *, s32);

typedef struct MenuPage MenuPage;
typedef struct MenuItem MenuItem;
typedef struct MenuState MenuState;

/* Menu page (gMenuState+0x28 current / +0x30 incoming): selected item at
 * +8, per-frame updateFn at +0x18, cancelFn at +0x24 (see cancel_menu). */
struct MenuPage {
    u8 pad00[0x18];
    void (*updateFn)(void *);
    u8 pad1C[8];
    void (*cancelFn)(void);
};

/* Global menu state machine (gMenuState): current page at +0x28, page
 * fading in at +0x30, flags at +0x36 (0x80 locks input while a transition
 * runs; 0x81/0x82 request finish/transition). */
struct MenuState {
    u8 pad00[0x28];
    MenuPage *currentMenu;
    u8 pad2C[4];
    MenuPage *incomingMenu;
    u8 pad34[2];
    u16 flags;
    s16 fadeAlpha;
};

/* Selected menu item: flags at +0x1E select the activation action,
 * value (TextValue*) at +0x28, onActivate callback at +0x2C, nextMenu
 * at +0x30. */
struct MenuItem {
    u8 pad00[0x1E];
    u16 flags;
    u8 pad20[8];
    void *value;
    void (*onActivate)(MenuState *);
    MenuPage *nextMenu;
};

/* Runs the selected item's action by its flag bits (finish 2 / cancel 4 /
 * transition 8, mutually exclusive), then calls the item's onActivate
 * callback with the menu state if it has one. */
void activate_menu_item(MenuState *menu, MenuItem *item) {
    u16 flags;
    void (*onActivate)(MenuState *);

    flags = item->flags;
    if (flags & 2) {
        mark_object_finished(menu);
    } else if (flags & 4) {
        cancel_menu(menu);
    } else if (flags & 8) {
        begin_menu_transition(menu, (s32)item->nextMenu);
        if (item->flags & 0x200) {
            menu->flags |= 0x200;
        }
    }
    onActivate = item->onActivate;
    if (onActivate != NULL) {
        onActivate(menu);
    }
}
