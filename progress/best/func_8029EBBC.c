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
f32 func_80236880(s32);                             /* extern */
M2C_UNK func_8025DCDC(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK func_8025DD7C(M2C_UNK *, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK func_80267F78(f32, void *, M2C_UNK, M2C_UNK); /* extern */
s32 func_80296698(M2C_UNK);                         /* extern */
s32 func_80296738(M2C_UNK);                         /* extern */
s32 func_802968C0(M2C_UNK, M2C_UNK);                /* extern */
M2C_UNK func_802A1FCC(f32, M2C_UNK *, s32, M2C_UNK); /* extern */
extern M2C_UNK D_2158DC;
extern s32 D_8005EA2C;
extern M2C_UNK D_80075518;
extern M2C_UNK D_80075568;
extern M2C_UNK D_8007DB88;

void func_8029EBBC(void *arg0) {
    f32 sp24;
    f32 sp28;
    M2C_UNK sp30;
    s32 sp48;
    f32 sp4C;
    s32 sp50;
    f32 sp54;
    f32 sp58;
    f32 sp5C;
    f32 sp60;
    s32 sp94;
    s32 sp98;
    s32 sp9C;
    s8 spA0;
    s32 spB0;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f7;
    f32 temp_f7_2;
    f32 var_f3;
    f64 var_f12;
    s32 temp_v0;
    s32 temp_v0_2;
    s32 temp_v1;
    s32 temp_v1_2;
    s32 var_v0;
    s32 var_v1;

    if (M2C_FIELD(arg0, s8 *, 0x73) == 0) {
        M2C_FIELD(arg0, f32 *, 0x28) = func_80236880(D_8005EA2C);
        temp_f7 = M2C_FIELD(arg0, f32 *, 0x58) + (M2C_FIELD(arg0, f32 *, 0x5C) * M2C_FIELD(&D_8007DB88, f32 *, 4));
        temp_v1 = func_80296698(0x1D) - 1;
        M2C_FIELD(arg0, f32 *, 0x58) = temp_f7;
        if ((temp_v1 != 0) && ((f32) temp_v1 < temp_f7)) {
            M2C_FIELD(arg0, f32 *, 0x58) = (f32) ((s32) temp_f7 % temp_v1);
        }
        temp_f7_2 = M2C_FIELD(arg0, f32 *, 0xC);
        if (temp_f7_2 <= 0.0f) {
            temp_f0 = M2C_FIELD(arg0, f32 *, 0) - M2C_FIELD(&D_80075568, f32 *, 0x24);
            temp_f0_2 = (M2C_FIELD(arg0, f32 *, 4) - M2C_FIELD(&D_80075568, f32 *, 0x28)) + *(f32 *)0x215DBC;
            temp_f0_3 = M2C_FIELD(arg0, f32 *, 8) - M2C_FIELD(&D_80075568, f32 *, 0x2C);
            if (M2C_FIELD(arg0, f32 *, 0x4C) == *(f32 *)0x215DC0) {
                sp24 = M2C_FIELD(arg0, f32 *, 4);
                sp28 = M2C_FIELD(arg0, f32 *, 8);
                var_f3 = *(f32 *)0x215DC8;
                var_v1 = 0x65;
                sp24 += *(f32 *)0x215DC4;
            } else {
                var_f3 = *(f32 *)0x215DCC;
                var_v1 = 5;
                sp24 = M2C_FIELD(arg0, f32 *, 4);
                sp28 = M2C_FIELD(arg0, f32 *, 8);
            }
            if ((*(f32 *)0x215DD0 <= M2C_FIELD(arg0, f32 *, 0x4C)) && (((temp_f0 * temp_f0) + (temp_f0_2 * temp_f0_2) + (temp_f0_3 * temp_f0_3)) < var_f3)) {
                temp_v0 = var_v1 * 0x64;
                var_f12 = (f64) temp_v0;
                if (temp_v0 < 0) {
                    var_f12 += *(f64 *)0x215DD8;
                }
                func_80267F78((f32) var_f12, arg0, 3, 0x16);
                var_v0 = func_80113AD0();
                temp_v1_2 = var_v0;
                if (temp_v1_2 < 0) {
                    var_v0 = temp_v1_2 + 3;
                }
                func_802A1FCC(*(f32 *)0x215DE0, &D_80075518, *(s32 *)(((temp_v1_2 - ((var_v0 >> 2) * 4)) * 4) + &D_2158DC), 0);
                M2C_FIELD(arg0, f32 *, 0xC) = *(f32 *)(f32 *)0x215DE4;
            }
        } else {
            M2C_FIELD(arg0, f32 *, 0xC) = (f32) (temp_f7_2 - M2C_FIELD(&D_8007DB88, f32 *, 4));
        }
    }
    temp_v0_2 = func_80296738(0x1D) + ((s32) M2C_FIELD(arg0, f32 *, 0x58) * 0x10);
    spB0 = temp_v0_2;
    if (temp_v0_2 != 0) {
        sp54 = M2C_FIELD(arg0, f32 *, 0);
        sp58 = M2C_FIELD(arg0, f32 *, 4);
        sp5C = M2C_FIELD(arg0, f32 *, 8);
        sp48 = M2C_FIELD(arg0, s32 *, 0x24);
        sp4C = M2C_FIELD(arg0, f32 *, 0x28);
        sp50 = M2C_FIELD(arg0, s32 *, 0x2C);
        sp94 = func_802968C0(0xB, 0);
        sp9C = 0;
        sp98 = 0;
        spA0 = 0xFF;
        sp60 = M2C_FIELD(arg0, f32 *, 0x4C);
        func_8025DCDC(0xFF, 0xFF, 0xFF, 0xFF);
        func_8025DD7C(&sp30, 4, 6, 0);
    }
}
