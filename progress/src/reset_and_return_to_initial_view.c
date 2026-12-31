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

M2C_UNK set_pending_other_mode_l_bit_0x40();                            /* extern */
M2C_UNK teardown_active_game_session();                            /* extern */
extern M2C_UNK gInitialView;
extern s8 gCurrentViewChanged;
extern M2C_UNK *gCurrentView;

void reset_and_return_to_initial_view(void) {
    teardown_active_game_session();
    set_pending_other_mode_l_bit_0x40();
    gCurrentViewChanged = 1;
    gCurrentView = &gInitialView;
}

