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

M2C_UNK func_80109918(void *, M2C_UNK, M2C_UNK);    /* extern */
M2C_UNK func_80239398(s32, void *, M2C_UNK, M2C_UNK, s32); /* extern */
void *func_8023C3E0();                              /* extern */
s32 func_80261408(void *);                          /* extern */
s32 func_8026E2F4(M2C_UNK);                         /* extern */
M2C_UNK func_802D0B28(s32, s16, M2C_UNK);           /* extern */
extern s32 D_8005EA0C;
extern s32 D_8005EA14;
extern s32 D_80074BB0;

s32 func_80262B54(void *arg0, M2C_UNK arg1) {
    void *temp_s1;
    void *var_a0;

    temp_s1 = func_8023C3E0();
    func_802D0B28(D_8005EA14, M2C_FIELD(arg0, s16 *, 0x24), 1);
    M2C_FIELD(temp_s1, f32 *, 0x24) = (f32) M2C_FIELD(arg0, f32 *, 4);
    M2C_FIELD(temp_s1, f32 *, 0x28) = (f32) M2C_FIELD(arg0, f32 *, 8);
    M2C_FIELD(temp_s1, s32 *, 0x18) = 0;
    M2C_FIELD(temp_s1, s32 *, 0x1C) = 0;
    M2C_FIELD(temp_s1, s32 *, 0x20) = 0;
    M2C_FIELD(temp_s1, s32 *, 0xC) = 0;
    M2C_FIELD(temp_s1, s32 *, 0x10) = 0;
    M2C_FIELD(temp_s1, s32 *, 0x14) = 0;
    M2C_FIELD(temp_s1, s32 *, 0x64) = 0;
    M2C_FIELD(temp_s1, s32 *, 0x80) = 0;
    M2C_FIELD(temp_s1, s32 *, 0x84) = 0;
    M2C_FIELD(temp_s1, s32 *, 0x68) = 0;
    M2C_FIELD(temp_s1, s32 *, 0x6C) = 0;
    M2C_FIELD(temp_s1, s32 *, 0x30) = 0;
    M2C_FIELD(temp_s1, f32 *, 0x2C) = (f32) M2C_FIELD(arg0, f32 *, 0xC);
    M2C_FIELD(temp_s1, s16 *, 0x7E) = 0;
    M2C_FIELD(temp_s1, s16 *, 0x7A) = 0;
    M2C_FIELD(temp_s1, u8 *, 0x71) = (u8) M2C_FIELD(arg0, u8 *, 0x25);
    if (D_80074BB0 != 0xC) {
        if (D_80074BB0 != 0xE) {

        } else {
            var_a0 = temp_s1 + 0x24;
            if (func_8026E2F4(0x64) != 0) {
                goto block_6;
            }
            goto block_7;
        }
    } else {
        var_a0 = temp_s1 + 0x24;
        if (func_8026E2F4(0x63) == 0) {
block_7:
            func_80239398(*(s32 *)((D_8005EA0C * 4) + func_80261408(var_a0)), temp_s1, arg1, 0, 0x10000);
        } else {
block_6:
            func_80109918(var_a0, 0x7F, 0x10D);
        }
    }
    return 1;
}
