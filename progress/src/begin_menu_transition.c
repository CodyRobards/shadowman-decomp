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

/**
 * Queue a menu page transition: store nextMenu (the selected item's next page, per activate_menu_item)
 * as the pending next menu at menuState+0x30 and set flags bits 0x80 (input lock while transitioning)
 * and 0x2 (transition request) at +0x36. rotate_menu_pending_result consumes the pending page.
 */
void begin_menu_transition(void *menuState, s32 nextMenu) {
    M2C_FIELD(menuState, s32 *, 0x30) = nextMenu;
    M2C_FIELD(menuState, u16 *, 0x36) = (u16) (M2C_FIELD(menuState, u16 *, 0x36) | 0x82);
}

