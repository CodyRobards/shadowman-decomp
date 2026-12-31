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

M2C_UNK mark_object_finished(s32);                         /* extern */
M2C_UNK start_screen_fade(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, s32); /* extern */
M2C_UNK perform_sine_state_message_handshake();                            /* extern */
extern M2C_UNK D_2286E8;
extern M2C_UNK *gPreviousView;
extern s32 D_8007DC08;

/**
 * Exit/teardown callback (no direct callers; reached through a pointer/table) for a view or menu
 * object: performs the perform_sine_state_message_handshake message handshake, sets the state word at D_8007DC08 to 3, starts
 * a mode-4 screen fade of duration 60, flags the given object finished (mark_object_finished ORs 0x81
 * into its +0x36 flags), and sets gPreviousView to the view descriptor at D_2286E8.
 */
void finish_object_and_start_exit_fade(s32 finishedObject) {
    perform_sine_state_message_handshake();
    D_8007DC08 = 3;
    start_screen_fade(4, 0x3C, 0, 0, 0);
    mark_object_finished(finishedObject);
    gPreviousView = &D_2286E8;
}

