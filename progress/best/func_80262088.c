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

M2C_UNK func_8025BA08(f32 *, f32 *, s32, s32, s32, s32); /* extern */
s32 func_8026D7D0(M2C_UNK *);                       /* extern */
s32 func_802D0B28(s32, s16, M2C_UNK);               /* extern */
extern M2C_UNK D_20DC98;
extern M2C_UNK D_20DCA8;
extern s32 D_8005EA14;
extern s32 D_80074BB0;
extern s32 D_80075F10;
extern s8 D_80075F21;

s32 func_80262088(void *arg0, s32 arg1) {
    f32 sp18;
    f32 sp1C;
    f32 sp20;
    f32 sp28;
    f32 sp2C;
    s32 sp30;
    s32 var_v0;

    if (M2C_FIELD(((arg1 * 0x2C) + D_80075F10), s16 *, 4) == -1) {
        return 0;
    }
    sp18 = M2C_FIELD(arg0, f32 *, 4);
    sp1C = M2C_FIELD(arg0, f32 *, 8);
    sp20 = M2C_FIELD(arg0, f32 *, 0xC);
    sp28 = (f32) M2C_FIELD(arg0, s32 *, 0x10);
    sp2C = (f32) M2C_FIELD(arg0, s32 *, 0x14);
    sp30 = 0;
    if (D_80075F21 == 0x17) {
        if ((D_80074BB0 == 4) && ((func_8026D7D0(&D_20DC98) == M2C_FIELD(arg0, s32 *, 0x20)) || (func_8026D7D0(&D_20DCA8) == M2C_FIELD(arg0, s32 *, 0x20)))) {
            return 1;
        }
        goto block_8;
    }
block_8:
    var_v0 = func_802D0B28(D_8005EA14, M2C_FIELD(arg0, s16 *, 0x24), 1);
    if (var_v0 != 0) {
        func_8025BA08(&sp18, &sp28, arg1 + 0x225, M2C_FIELD(arg0, s32 *, 0x18), M2C_FIELD(arg0, s32 *, 0x1C), D_80075F10 + (arg1 * 0x2C));
        var_v0 = 1;
    }
    return var_v0;
}
