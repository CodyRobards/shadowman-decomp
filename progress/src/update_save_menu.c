typedef struct MenuItem MenuItem;
struct MenuItem {
    char *text[7];
    u16 pad1C;
    u16 flags;
    s32 pad20[5];
    MenuItem *next;
    MenuItem *previous;
};
typedef struct { s32 pad[2]; MenuItem *selected; } MenuList;
typedef struct { u8 pad00[0x28]; MenuList *menu; u8 pad2C[0xA]; u16 flags; } MenuOwner;
typedef struct { char name[0x38]; s16 count; u8 used; u8 valid; } MenuRow;
typedef struct {
    u8 header[0x20];
    MenuRow rows[16];
    s32 pad3E0;
    u32 mode;
    u8 active;
    u8 alternate;
    u8 pad3EA[2];
    u8 first;
    u8 start;
    u8 tail;
    u8 skip;
    u8 selected;
    u8 option0;
    u8 option2;
    u8 option1;
    u8 cancel;
    u8 pad3F5;
    u16 ready;
    u8 pad3F8[4];
    u16 timer;
} MenuState;

extern MenuState gSaveMenuState;
extern u8 gSaveMenuActive;
extern struct { u8 pad[0x8E]; u8 language; } gEffectState;
extern MenuList *gSaveMenuList;
extern s32 gPadPressed;
extern char str_fmt_used_slot[], str_fmt_free_slot[], str_suffix_one[], str_suffix_many[];

void poll_save_menu_status(MenuOwner *);
void set_menu_mode(MenuOwner *, s32);
void activate_menu_row(MenuOwner *);
void cancel_menu(MenuOwner *);
s32 get_selected_index(MenuList *);
MenuItem *get_menu_item(MenuList *, s32);
s32 sprintf(char *, const char *, ...);

/**
 * Runs one frame of the save-slot menu.
 * It polls the pad, keeps the special rows' highlight flags in step with the menu
 * state, turns presses into mode changes, cancels or row activation, scrolls the
 * 16-slot list, and rewrites every visible row's text with its slot number and name.
 * Rows that are not valid for the current mode are grayed out.
 */
void update_save_menu(MenuOwner *owner) {
    s32 selection;
    MenuItem *item;

    poll_save_menu_status(owner);
    if (owner->menu == NULL) {
        return;
    }
    selection = get_selected_index(owner->menu);
    if (gSaveMenuActive) {
        if (gSaveMenuState.option2) {
            item = get_menu_item(owner->menu, gSaveMenuState.option2);
            item->flags &= 0xFF7F;
            gSaveMenuState.alternate = 0;
            if (gSaveMenuState.timer < 0x49 || !gSaveMenuState.ready) {
                if (gSaveMenuState.active) {
                    gSaveMenuState.alternate = 1;
                } else {
                    item->flags |= 0x80;
                }
            }
        }
        if (gSaveMenuState.option1) {
            item = get_menu_item(owner->menu, gSaveMenuState.option1);
            if (gSaveMenuState.active) {
                item->flags &= 0xFF7F;
            } else {
                item->flags |= 0x80;
            }
        }
        if ((gPadPressed & 0x9000) && !(owner->flags & 0x80)) {
            if (selection == gSaveMenuState.option0) {
                if (!(get_menu_item(owner->menu, selection)->flags & 0x80)) {
                    gSaveMenuState.selected = selection;
                    set_menu_mode(owner, 0);
                }
            } else if (selection == gSaveMenuState.option2) {
                if (!(get_menu_item(owner->menu, selection)->flags & 0x80)) {
                    gSaveMenuState.selected = selection;
                    set_menu_mode(owner, 2);
                }
            } else if (selection == gSaveMenuState.option1) {
                if (!(get_menu_item(owner->menu, selection)->flags & 0x80)) {
                    gSaveMenuState.selected = selection;
                    set_menu_mode(owner, 1);
                }
            } else if (selection == gSaveMenuState.cancel) {
                cancel_menu(owner);
            } else if (selection >= gSaveMenuState.start) {
                activate_menu_row(owner);
            }
        } else if ((gPadPressed & 0x4000) && !(owner->flags & 0x80)) {
            if (selection >= gSaveMenuState.start) {
                owner->menu->selected = get_menu_item(owner->menu, gSaveMenuState.selected);
                gSaveMenuState.mode = 3;
            } else {
                cancel_menu(owner);
            }
        } else if (selection >= gSaveMenuState.start) {
            if (gSaveMenuState.first && selection < gSaveMenuState.start + gSaveMenuState.skip) {
                gSaveMenuState.first--;
                owner->menu->selected = owner->menu->selected->next;
            }
            if (gSaveMenuState.first < 16 - gSaveMenuState.tail && selection > gSaveMenuState.start + gSaveMenuState.skip) {
                gSaveMenuState.first++;
                owner->menu->selected = owner->menu->selected->previous;
            }
        }
        item = get_menu_item(gSaveMenuList, gSaveMenuState.start);
        for (selection = gSaveMenuState.first; item != NULL; selection++) {
            if (selection >= 16) {
                break;
            }
            item->flags &= 0xFF7F;
            switch (gSaveMenuState.mode) {
            case 2:
                if (gSaveMenuState.alternate && !gSaveMenuState.rows[selection].valid) {
                    item->flags |= 0x80;
                }
                break;
            case 1:
                if (!gSaveMenuState.rows[selection].valid) {
                    item->flags |= 0x80;
                }
                break;
            case 0:
                if (gSaveMenuState.rows[selection].used) {
                    item->flags |= 0x80;
                }
                break;
            }
            if (gSaveMenuState.rows[selection].used) {
                sprintf(item->text[gEffectState.language], str_fmt_used_slot, selection + 1, gSaveMenuState.rows[selection].name);
            } else {
                sprintf(item->text[gEffectState.language], str_fmt_free_slot, selection + 1, gSaveMenuState.rows[selection].name,
                              gSaveMenuState.rows[selection].count, gSaveMenuState.rows[selection].count == 1 ? str_suffix_one : str_suffix_many);
            }
            item = item->next;
        }
    } else if (selection >= gSaveMenuState.start) {
        owner->menu->selected = get_menu_item(owner->menu, gSaveMenuState.selected);
        gSaveMenuState.mode = 3;
    }
}
