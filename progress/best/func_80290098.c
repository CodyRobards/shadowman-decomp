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

s32 func_80113AD0();                                /* extern */
M2C_UNK func_8023A0DC(M2C_UNK, M2C_UNK, f32, f32 *, void *); /* extern */
M2C_UNK func_8023B094(void *);                      /* extern */
M2C_UNK func_80270E0C(f32, s32, s32);               /* extern */
M2C_UNK func_802737DC();                            /* extern */
M2C_UNK func_80276EC0(f32, f32, s32, M2C_UNK);      /* extern */
extern void *D_8006A4FC;
extern void *D_8007AFF8;

/* Warning: Gap in callee-saved word stack region.
 * Saved: [0x28, 0x2c, 0x38, 0x3c], gap at: 0x30. */
void func_80290098(f32 arg0) {
    s32 sp20;
    f32 sp18;
    s32 temp_ret;

    func_8023B094(D_8006A4FC);
    func_8023A0DC(0, 0, arg0, &sp18, D_8006A4FC + 0x34);
    func_80276EC0(sp18, M2C_FIELD(D_8006A4FC, f32 *, 0x10), sp20, 0x60);
    if (M2C_FIELD(D_8007AFF8, u8 *, 0x39) != 0) {
        M2C_FIELD(D_8006A4FC, f32 *, 0xC) = 0.0f;
        M2C_FIELD(D_8006A4FC, f32 *, 0x10) = 0.0f;
        M2C_FIELD(D_8006A4FC, f32 *, 0x14) = 0.0f;
        if (M2C_FIELD(D_8007AFF8, u16 *, 0x9A) == 1) {
            func_802737DC();
            return;
        }
        temp_ret = func_80113AD0();
        func_80270E0C((f32) ((s8) (temp_ret % 63) + 0x3F), temp_ret / 63, MULT_HI(temp_ret, 0x82082083));
    }
}
