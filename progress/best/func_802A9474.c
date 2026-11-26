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

M2C_UNK func_8025DCDC(s32, s32, s32, s32);          /* extern */
M2C_UNK func_8025DD7C(M2C_UNK *, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
s32 func_80296738(s32);                             /* extern */
s32 func_802968C0(M2C_UNK, M2C_UNK);                /* extern */
M2C_UNK func_802A5D00(void *, M2C_UNK *);           /* extern */
f32 func_802A65D0(void *, M2C_UNK, M2C_UNK);        /* extern */
extern s32 D_8002C794;

void func_802A9474(void *arg0) {
    M2C_UNK sp10;
    f32 sp28;
    f32 sp2C;
    f32 sp30;
    s32 sp34;
    s32 sp38;
    s32 sp3C;
    f32 sp40;
    M2C_UNK sp44;
    s32 sp74;
    s32 sp78;
    s32 sp7C;
    s8 sp80;
    s32 sp90;
    f32 temp_f0;
    f32 temp_f5;
    s32 temp_v0;
    s32 var_s1;

    temp_f0 = (M2C_FIELD(arg0, f32 *, 0x30) / M2C_FIELD(arg0, f32 *, 0x2C)) * *(f32 *)0x216408;
    temp_f5 = *(f32 *)0x21640C;
    if (temp_f5 <= temp_f0) {
        var_s1 = ((s32) (temp_f0 - temp_f5) | 0x80000000) & 0xFF;
    } else {
        var_s1 = (s32) temp_f0 & 0xFF;
    }
    if (var_s1 != 0) {
        temp_v0 = func_80296738(D_8002C794);
        sp90 = temp_v0;
        if (temp_v0 != 0) {
            sp90 = temp_v0 + ((s32) M2C_FIELD(arg0, f32 *, 0x60) * 0x10);
            sp34 = M2C_FIELD(arg0, s32 *, 0x54);
            sp38 = M2C_FIELD(arg0, s32 *, 0x58);
            sp3C = M2C_FIELD(arg0, s32 *, 0x5C);
            sp74 = func_802968C0(0x15, 0);
            sp30 = 0.0f;
            sp28 = 0.0f;
            sp7C = 0;
            sp78 = 0;
            sp80 = 0xFF;
            sp2C = *(f32 *)0x216410;
            sp40 = func_802A65D0(arg0, 0x3F800000, 0x3F733333);
            func_802A5D00(arg0 + 0x6C, &sp44);
            func_8025DCDC(var_s1, var_s1, var_s1, var_s1);
            func_8025DD7C(&sp10, 6, 0x46, -1);
        }
    }
}
