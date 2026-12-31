typedef struct { s32 stack[13]; u16 count; } MenuStack;
typedef struct { s32 unk0; s32 currentMenuId; s32 data; } MenuDriver;
extern u8 gPendingMenuOpen;
extern s32 gPadButtons;
extern MenuStack gMenuState;
extern MenuDriver *D_8007DB68;
extern char gSaveMenuState[];
void osCreateMesgQueue(void *, void *, s32);
void poll_controller_pads(void);
void open_menu_screen(s32);
void open_save_menu(MenuStack *);

/**
 * One-shot menu opener, called at the end of init_game_mode. If a menu open is pending
 * (gPendingMenuOpen), it creates the message queue inside gSaveMenuState (+0x18, 2 slots),
 * polls the pads, then opens the main menu screen at driver data + 0x500 when START
 * (0x1000) is pressed -- pushing the current menu id onto the menu stack -- or the save
 * menu otherwise. The pending flag is cleared either way.
 */
void open_menu_or_save_menu(void) {
    MenuStack *menuStack = &gMenuState;
    if (gPendingMenuOpen != 0) {
        osCreateMesgQueue(gSaveMenuState, gSaveMenuState + 0x18, 2);
        poll_controller_pads();
        if (gPadButtons & 0x1000) {
            open_menu_screen(D_8007DB68->data + 0x500);
            menuStack->stack[(s16)menuStack->count++] = D_8007DB68->currentMenuId;
        } else {
            open_save_menu(menuStack);
        }
        gPendingMenuOpen = 0;
    }
}
