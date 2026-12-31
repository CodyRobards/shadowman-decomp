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

s32 report_result();

/**
 * When the menu state's 0x100 flag is set, takes the pending menu pointer from the +0x30 slot (flag
 * 0x20) or the +0x2C slot (flag 0x40), clears that slot, installs it as the current menu at +0x28 if
 * that slot is empty, clears flags 0x100/0x20/0x40, and re-reports the pointer via report_result.
 * Called by open_menu_entry_screen on gMenuState after opening a menu screen.
 */
void rotate_menu_pending_result(void *menuState) {
    s32 pendingMenu;
    u16 flags;

    flags = M2C_FIELD(menuState, u16 *, 0x36);
    pendingMenu = 0;
    if (flags & 0x100) {
        if (flags & 0x20) {
            pendingMenu = M2C_FIELD(menuState, s32 *, 0x30);
            M2C_FIELD(menuState, s32 *, 0x30) = 0;
        } else if (flags & 0x40) {
            pendingMenu = M2C_FIELD(menuState, s32 *, 0x2C);
            M2C_FIELD(menuState, s32 *, 0x2C) = 0;
        }
        if (M2C_FIELD(menuState, s32 *, 0x28) == 0) {
            M2C_FIELD(menuState, s32 *, 0x28) = pendingMenu;
        }
        M2C_FIELD(menuState, u16 *, 0x36) &= 0xFE1F;
        report_result(menuState, pendingMenu);
    }
}

