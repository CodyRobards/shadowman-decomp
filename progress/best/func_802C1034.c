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

f64 func_8011B670(f64, f64, s32, f32, f32);         /* extern */
f32 func_8011B7E0(f32, f32, f32, f32);              /* extern */
M2C_UNK func_8022B090();                            /* extern */
M2C_UNK func_8022B588(M2C_UNK *);                   /* extern */
M2C_UNK func_8023B094(M2C_UNK *);                   /* extern */
M2C_UNK func_8023CEE0(M2C_UNK *, M2C_UNK *);        /* extern */
M2C_UNK func_80262ED8();                            /* extern */
extern s32 D_80030C74;
extern s32 D_80030E34;
extern s32 D_80030E3C;
extern f32 D_80044E9C;
extern s32 D_80045678;
extern s32 D_8004567C;
extern M2C_UNK D_80045680;
extern s8 D_80072D0C;
extern M2C_UNK D_80075518;
extern M2C_UNK D_80075568;
extern f32 D_8007BDA0;
extern void *D_8007BE78;
extern M2C_UNK D_8007DC30;

void func_802C1034(void *arg0) {
    f32 sp30;
    f32 sp34;
    f32 sp38;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f0_4;
    f32 temp_f0_5;
    f32 temp_f0_6;
    f32 temp_f12;
    f32 temp_f12_2;
    f32 temp_f14;
    f32 temp_f2;
    f32 temp_f3;
    f32 temp_f4;
    f32 var_f8;
    s16 temp_v1;
    s32 temp_v1_3;
    void *temp_s0;
    void *temp_v1_2;

    temp_v1 = M2C_FIELD(arg0, s16 *, 0x14);
    if ((temp_v1 == D_8004567C) && (D_80030E34 < 3) && ((temp_s0 = M2C_FIELD(arg0, M2C_UNK **, 8), (temp_v1 != 0x27)) || !(M2C_FIELD(temp_s0, u16 *, 0x7E) & 0x1000)) && (temp_v1_2 = temp_s0 + 0x34, temp_f3 = (M2C_FIELD(&D_80045680, f32 *, 0) * M2C_FIELD(temp_s0, f32 *, 0x34)) + (M2C_FIELD(&D_80045680, f32 *, 4) * M2C_FIELD(temp_v1_2, f32 *, 4)) + (M2C_FIELD(&D_80045680, f32 *, 8) * M2C_FIELD(temp_v1_2, f32 *, 8)), sp30 = temp_f3, temp_f2 = (M2C_FIELD(&D_80045680, f32 *, 0) * M2C_FIELD(temp_v1_2, f32 *, 0xC)) + (M2C_FIELD(&D_80045680, f32 *, 4) * M2C_FIELD(temp_v1_2, f32 *, 0x10)) + (M2C_FIELD(&D_80045680, f32 *, 8) * M2C_FIELD(temp_v1_2, f32 *, 0x14)), sp34 = temp_f2, temp_f4 = (M2C_FIELD(&D_80045680, f32 *, 0) * M2C_FIELD(temp_v1_2, f32 *, 0x18)) + (M2C_FIELD(&D_80045680, f32 *, 4) * M2C_FIELD(temp_v1_2, f32 *, 0x1C)) + (M2C_FIELD(&D_80045680, f32 *, 8) * M2C_FIELD(temp_v1_2, f32 *, 0x20)), sp38 = temp_f4, temp_f0 = (M2C_FIELD(temp_s0, f32 *, 0x24) + temp_f3) - M2C_FIELD(&D_80075568, f32 *, 0x24), temp_f0_2 = (M2C_FIELD(temp_s0, f32 *, 0x28) + temp_f2) - M2C_FIELD(&D_80075568, f32 *, 0x28), temp_f0_3 = (M2C_FIELD(temp_s0, f32 *, 0x2C) + temp_f4) - M2C_FIELD(&D_80075568, f32 *, 0x2C), (((temp_f0 * temp_f0) + (temp_f0_2 * temp_f0_2) + (temp_f0_3 * temp_f0_3)) <= *(f32 *)0x218288))) {
        temp_f12 = M2C_FIELD(temp_s0, f32 *, 0) - M2C_FIELD(&D_80075568, f32 *, 0x24);
        temp_f14 = M2C_FIELD(temp_s0, f32 *, 8) - M2C_FIELD(&D_80075568, f32 *, 0x2C);
        temp_f0_4 = *(f32 *)0x218290;
        var_f8 = fabsf(M2C_FIELD(&D_80075568, f32 *, 0x1C) - (func_8011B7E0(temp_f12, temp_f14, temp_f12, temp_f14) * *(f32 *)0x21828C));
        if (temp_f0_4 < var_f8) {
            var_f8 -= temp_f0_4;
        }
        if ((var_f8 < D_80044E9C) || ((temp_f0_4 - D_80044E9C) < var_f8)) {
            D_80045678 = 1;
            D_8007BE78 = arg0;
            func_8022B588(&D_8007DC30);
            func_8022B090();
            if (D_8004567C == 0x220) {
                M2C_FIELD(&D_80075568, f32 *, 0x1C) = (f32) (M2C_FIELD(temp_s0, f32 *, 0x1C) - *(f32 *)0x218294);
                M2C_FIELD(&D_80075568, f32 *, 0x24) = (f32) (M2C_FIELD(temp_s0, f32 *, 0x24) + sp30);
                M2C_FIELD(&D_80075568, f32 *, 0x28) = (f32) (M2C_FIELD(temp_s0, f32 *, 0x28) + sp34);
                D_80072D0C = 0;
                M2C_FIELD(&D_80075568, f32 *, 0x2C) = (f32) (M2C_FIELD(temp_s0, f32 *, 0x2C) + sp38);
                return;
            }
            temp_v1_3 = D_80030E34;
            D_80030C74 = 1;
            D_80030E34 = 5;
            D_80030E3C = temp_v1_3;
            if (D_8004567C == 0x221) {
                M2C_FIELD(&D_80075568, f32 *, 0x24) = (f32) (M2C_FIELD(temp_s0, f32 *, 0x24) + sp30);
                M2C_FIELD(&D_80075568, f32 *, 0x2C) = (f32) (M2C_FIELD(temp_s0, f32 *, 0x2C) + sp38);
                func_8023B094(&D_80075568);
                func_8023CEE0(&D_80075568, &D_80075518);
                D_80030E34 = 8;
            } else {
                if (D_8004567C != 0x206) {
                    M2C_FIELD(&D_80075568, f32 *, 0x24) = (f32) (M2C_FIELD(temp_s0, f32 *, 0x24) + sp30);
                    M2C_FIELD(&D_80075568, f32 *, 0x2C) = (f32) (M2C_FIELD(temp_s0, f32 *, 0x2C) + sp38);
                }
                temp_f12_2 = M2C_FIELD(temp_s0, f32 *, 0) - M2C_FIELD(&D_80075568, f32 *, 0x24);
                temp_f0_5 = M2C_FIELD(temp_s0, f32 *, 8) - M2C_FIELD(&D_80075568, f32 *, 0x2C);
                temp_f0_6 = (f32) (func_8011B670((f64) temp_f12_2, (f64) temp_f0_5, D_8004567C, temp_f12_2, temp_f0_5) * *(f64 *)0x218298);
                M2C_FIELD(&D_80075568, f32 *, 0x1C) = temp_f0_6;
                M2C_FIELD(&D_80075568, f32 *, 0x1C) = (f32) (temp_f0_6 + D_8007BDA0);
                func_8023B094(&D_80075568);
                func_8023CEE0(&D_80075568, &D_80075518);
            }
            func_80262ED8();
        }
    }
}
