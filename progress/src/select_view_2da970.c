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

extern s32 gViewRecord2DA970;
extern s8 gCurrentViewChanged;
extern void *gCurrentView;

/**
 * Selects the view record at 0x2DA970 (the record immediately after gInitialView in
 * the view-record segment; its contents are in a segment that is not loaded, so it
 * cannot be identified further) as the current view, and flags the view as changed
 * so the main loop rebuilds it. Same flag-and-select pair used for the other view
 * records in cleanup_and_switch_view and apply_pending_video_mode.
 */
void select_view_2da970(void) {
    gCurrentViewChanged = 1;
    gCurrentView = &gViewRecord2DA970;
}
