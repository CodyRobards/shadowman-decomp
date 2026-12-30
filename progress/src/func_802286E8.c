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
M2C_UNK func_8022EC80();                            /* extern */
extern M2C_UNK D_2D810C;
extern s8 gCurrentViewChanged;
extern M2C_UNK *gCurrentView;

void func_802286E8(void) {
    func_8022EC80();
    set_pending_other_mode_l_bit_0x40();
    gCurrentViewChanged = 1;
    gCurrentView = &D_2D810C;
}

