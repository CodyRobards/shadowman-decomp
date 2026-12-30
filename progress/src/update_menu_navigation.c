typedef struct { u8 data[0x28]; } MenuListEntry;
typedef struct { s32 count; s32 unk4; MenuListEntry *entries; } LoadedMenuList;
typedef struct { u8 pad[0xC]; s16 selectedIndex; u16 flags; } CurrentMenuSelection;

void set_incoming_menu_entry(s32 *, MenuListEntry *);
s32 update_and_draw_menu(void);
void update_frame_timing(void);
void update_input_state(void);
void exit_menu_and_restore_view(void);
extern s32 gInputPressed;
extern s32 gMenuState;
extern LoadedMenuList *gLoadedMenuObject;
extern CurrentMenuSelection *gCurrentMenuEntry;

/**
 * Per-frame menu navigation: updates frame timing and input, moves the selection down on pressed
 * bit 4 or up on bit 8 (wrapping around the loaded menu object's entry count) and sets the newly
 * selected entry as the incoming menu entry, then exits the menu when an exit button (mask 0x2700,
 * or 0x2000 when the current entry's flag bit 0 is set) is pressed or update_and_draw_menu returns 0.
 */
void update_menu_navigation(void) {
    s32 exitButtonMask;

    update_frame_timing();
    update_input_state();
    if (gInputPressed & 4) {
        if (--gCurrentMenuEntry->selectedIndex < 0) {
            gCurrentMenuEntry->selectedIndex = gLoadedMenuObject->count - 1;
        }
        set_incoming_menu_entry(&gMenuState, &gLoadedMenuObject->entries[gCurrentMenuEntry->selectedIndex]);
    } else if (gInputPressed & 8) {
        if (++gCurrentMenuEntry->selectedIndex >= gLoadedMenuObject->count) {
            gCurrentMenuEntry->selectedIndex = 0;
        }
        set_incoming_menu_entry(&gMenuState, &gLoadedMenuObject->entries[gCurrentMenuEntry->selectedIndex]);
    }
    exitButtonMask = 0x2700;
    if (gCurrentMenuEntry->flags & 1) {
        exitButtonMask = 0x2000;
    }
    if ((exitButtonMask & gInputPressed) || update_and_draw_menu() == 0) {
        exit_menu_and_restore_view();
    }
}
