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
 * Queues the next menu page, unless a menu transition is already in
 * progress (flags bit 0x100 set): stores the pending page in the
 * menu state's +0x30 slot (pendingNextMenu) and sets flag bits
 * 0x282 (0x200|0x80|0x2) so the menu state machine opens it next.
 * Called by queue_pending_next_menu_or_pop_back with the pending
 * page from gPendingNextMenuPage.
 */
void queue_next_menu_if_not_transitioning(MenuTransitionState *menuState, s32 pendingNextMenuPage) {
    u16 flags;

    flags = menuState->flags;
    if (!(flags & MENU_STATE_FLAG_PENDING_TRANSITION)) {
        menuState->flags = (u16)(flags | 0x282);
        menuState->pendingNextMenu = pendingNextMenuPage;
    }
}
