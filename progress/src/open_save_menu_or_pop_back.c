/* machine draft (m2c) for gcc-2.7.2-kmc -G0 -mips3 -mgp32 -mfp32 -O2, tried by autopilot */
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

M2C_UNK request_menu_stack_pop_or_finish(void *);                      /* extern */
M2C_UNK open_save_menu();                            /* extern */

/**
 * Clears the pending next menu (+0x30), opens the save menu, and if no next menu was queued while
 * opening, pops the menu stack or finishes the menu via request_menu_stack_pop_or_finish. Called
 * through a menu table (no direct callers).
 */
void open_save_menu_or_pop_back(void *menuState) {
    M2C_FIELD(menuState, s32 *, 0x30) = 0;
    open_save_menu();
    if (M2C_FIELD(menuState, s32 *, 0x30) == 0) {
        request_menu_stack_pop_or_finish(menuState);
    }
}

