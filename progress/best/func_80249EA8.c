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

M2C_UNK func_80109318(M2C_UNK, void *, M2C_UNK);    /* extern */
f64 func_8011BDB0(f64, s32);                        /* extern */
M2C_UNK func_80239C38(void *, void *);              /* extern */
M2C_UNK func_8023B630(void *, void *, void *);      /* extern */
M2C_UNK func_8029F170(s32 *, M2C_UNK, M2C_UNK, M2C_UNK, s32); /* extern */
extern M2C_UNK D_8002DC50;
extern s32 D_8002DC58;
extern s32 D_80052768;
extern s32 D_80074BB0;
extern s32 D_80074BF4;

void func_80249EA8(void *arg0) {
    s32 sp18;
    f32 sp1C;
    s32 sp20;
    f32 temp_f20_2;
    f32 temp_f20_4;
    f64 temp_f20;
    f64 temp_f20_3;
    s32 *var_v0;
    s32 temp_hi;
    s32 temp_hi_2;
    s32 temp_v1;
    s32 temp_v1_2;
    s32 var_v0_2;
    s32 var_v0_3;
    void *temp_s0;
    void *temp_s1;

    temp_s0 = M2C_FIELD(arg0, M2C_UNK **, 8);
    temp_s1 = M2C_FIELD(temp_s0, M2C_UNK **, 0x6C);
    var_v0 = &D_80074BF4;
    if (D_80074BF4 & 1) {
        if (M2C_FIELD(temp_s1, s32 *, 0) == 0) {
            M2C_FIELD(temp_s1, f32 *, 4) = (f32) M2C_FIELD(temp_s0, f32 *, 0x18);
            M2C_FIELD(temp_s1, f32 *, 8) = (f32) M2C_FIELD(temp_s0, f32 *, 0x1C);
            M2C_FIELD(temp_s1, s32 *, 0) = 1;
            M2C_FIELD(temp_s1, f32 *, 0xC) = (f32) M2C_FIELD(temp_s0, f32 *, 0x20);
        }
        if (((D_80074BB0 == 9) && (M2C_FIELD(temp_s0, s8 *, 0x71) == 0xC)) || ((D_80074BB0 == 0xC) && (M2C_FIELD(temp_s0, s8 *, 0x71) == 0x14))) {
            temp_hi = (s32) (D_80052768 + M2C_FIELD(temp_s0, s16 *, 0x7A)) % (s32) D_8002DC58;
            temp_f20 = (f64) M2C_FIELD(temp_s1, f32 *, 4);
            temp_f20_2 = (f32) (temp_f20 + (func_8011BDB0((f64) (((f32) temp_hi / (f32) D_8002DC58) * *(f32 *)0x202DF4), temp_hi) * (f64) M2C_FIELD(&D_8002DC50, f32 *, 4)));
            if (M2C_FIELD(temp_s0, f32 *, 0x18) < temp_f20_2) {
                if (M2C_FIELD(temp_s1, s32 *, 0x10) != -1) {
                    var_v0_2 = 1;
                } else {
                    func_80109318(0x1B1, temp_s0 + 0x24, 0);
                    var_v0_2 = 1;
                    M2C_FIELD(temp_s1, s32 *, 0) = 1;
                }
            } else {
                temp_v1 = M2C_FIELD(temp_s1, s32 *, 0x10);
                var_v0_2 = -1;
                if (temp_v1 == 1) {
                    M2C_FIELD(temp_s1, s32 *, 0) = temp_v1;
                    func_80109318(0x1B1, temp_s0 + 0x24, 0);
                    var_v0_2 = -1;
                }
            }
            M2C_FIELD(temp_s1, s32 *, 0x10) = var_v0_2;
            M2C_FIELD(temp_s0, f32 *, 0x18) = temp_f20_2;
            func_8023B630(temp_s0 + 0x18, temp_s0 + 0x34, temp_s0 + 0x24);
            var_v0 = (s32 *)0x80070000;
        } else {
            temp_hi_2 = (s32) (D_80052768 + M2C_FIELD(temp_s0, s16 *, 0x7A)) % (s32) D_8002DC58;
            temp_f20_3 = (f64) M2C_FIELD(temp_s1, f32 *, 0xC);
            temp_f20_4 = (f32) (temp_f20_3 + (func_8011BDB0((f64) (((f32) temp_hi_2 / (f32) D_8002DC58) * *(f32 *)0x202DF8), temp_hi_2) * (f64) M2C_FIELD(&D_8002DC50, f32 *, 4)));
            if (M2C_FIELD(temp_s0, f32 *, 0x20) < temp_f20_4) {
                var_v0_3 = 1;
                if (M2C_FIELD(temp_s1, s32 *, 0x10) == -1) {
                    M2C_FIELD(temp_s1, s32 *, 0) = 1;
                    func_80109318(0x1B1, temp_s0 + 0x24, 0);
                    var_v0_3 = 1;
                }
            } else {
                temp_v1_2 = M2C_FIELD(temp_s1, s32 *, 0x10);
                var_v0_3 = -1;
                if (temp_v1_2 == 1) {
                    M2C_FIELD(temp_s1, s32 *, 0) = temp_v1_2;
                    func_80109318(0x1B1, temp_s0 + 0x24, 0);
                    var_v0_3 = -1;
                }
            }
            M2C_FIELD(temp_s1, s32 *, 0x10) = var_v0_3;
            M2C_FIELD(temp_s0, f32 *, 0x20) = temp_f20_4;
            func_80239C38(temp_s0 + 0x18, temp_s0 + 0x34);
            M2C_FIELD(temp_s0, M2C_UNK32 *, 0x58) = (M2C_UNK32) M2C_FIELD(temp_s0, M2C_UNK32 *, 0x24);
            M2C_FIELD(temp_s0, M2C_UNK32 *, 0x5C) = (M2C_UNK32) M2C_FIELD(temp_s0, M2C_UNK32 *, 0x28);
            M2C_FIELD(temp_s0, M2C_UNK32 *, 0x60) = (M2C_UNK32) M2C_FIELD(temp_s0, M2C_UNK32 *, 0x2C);
            var_v0 = &D_80074BF4;
        }
    }
    if (*var_v0 & 2) {
        sp18 = M2C_FIELD(temp_s0, s32 *, 0);
        sp1C = M2C_FIELD(temp_s0, f32 *, 4);
        sp20 = M2C_FIELD(temp_s0, s32 *, 8);
        sp1C -= (f32) M2C_FIELD(M2C_FIELD(temp_s0, M2C_UNK **, 0x64), u16 *, 0x12) - *(f32 *)0x202DFC;
        M2C_FIELD(temp_s0, M2C_UNK32 *, 0x58) = 0;
        M2C_FIELD(temp_s0, M2C_UNK32 *, 0x5C) = 0;
        M2C_FIELD(temp_s0, M2C_UNK32 *, 0x60) = 0;
        func_8029F170(&sp18, 0x43C80000, 0x43960000, 0x43FA0000, 1);
        M2C_FIELD(temp_s0, M2C_UNK32 *, 0x58) = (M2C_UNK32) M2C_FIELD(temp_s0, M2C_UNK32 *, 0x24);
        M2C_FIELD(temp_s0, M2C_UNK32 *, 0x5C) = (M2C_UNK32) M2C_FIELD(temp_s0, M2C_UNK32 *, 0x28);
        M2C_FIELD(temp_s0, M2C_UNK32 *, 0x60) = (M2C_UNK32) M2C_FIELD(temp_s0, M2C_UNK32 *, 0x2C);
    }
}
