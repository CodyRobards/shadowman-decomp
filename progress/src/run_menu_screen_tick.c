/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */
#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

M2C_UNK update_input_state();                            /* extern */
M2C_UNK update_menu_cursor_and_selection();                            /* extern */
M2C_UNK draw_menu_screen();                            /* extern */
extern M2C_UNK gMainView;
extern M2C_UNK D_25FB40;
extern s8 gCurrentViewChanged;
extern s32 gInputPressed;
extern M2C_UNK *gCurrentView;
extern M2C_UNK *gPendingView;

/**
 * Per-frame update for the item-select menu view (called through a view pointer, not directly): polls
 * input, moves the cursor/selection, draws the menu, and if Start (0x2000) is pressed switches back to
 * the main view (gMainView / D_25FB40) and flags the view change.
 */
void run_menu_screen_tick(void) {
    update_input_state();
    update_menu_cursor_and_selection();
    draw_menu_screen();
    if (gInputPressed & 0x2000) {
        gPendingView = &gMainView;
        gCurrentViewChanged = 1;
        gCurrentView = &D_25FB40;
    }
}

