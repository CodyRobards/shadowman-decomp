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

M2C_UNK update_frame_timing();                            /* extern */
M2C_UNK update_input_state();                            /* extern */
M2C_UNK handle_menu_grid_input();                            /* extern */
M2C_UNK draw_menu_grid_and_detail();                            /* extern */
extern M2C_UNK D_25D6EC;
extern M2C_UNK D_25E928;
extern s8 gCurrentViewChanged;
extern s32 gInputPressed;
extern M2C_UNK *gCurrentView;
extern M2C_UNK *gPendingView;

/**
 * Per-frame update of the menu grid view: refreshes input state and frame timing, handles grid input
 * and draws the grid with its cursor/detail text. If pressed bit 0x2000 is set it switches away,
 * pointing gPendingView at D_25D6EC and gCurrentView at D_25E928 and flagging the view as changed.
 */
void update_menu_grid_frame(void) {
    update_input_state();
    update_frame_timing();
    handle_menu_grid_input();
    draw_menu_grid_and_detail();
    if (gInputPressed & 0x2000) {
        gPendingView = &D_25D6EC;
        gCurrentViewChanged = 1;
        gCurrentView = &D_25E928;
    }
}

