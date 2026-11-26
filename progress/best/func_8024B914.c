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
M2C_UNK func_802A5EC4(f32 *, f32 *, M2C_UNK *, M2C_UNK, s32, s32); /* extern */
extern M2C_UNK D_21788C;
extern M2C_UNK D_80052770;
extern f32 D_80074BC0;

void func_8024B914(void *arg0) {
    f32 sp18;
    f32 sp1C;
    f32 sp20;
    f32 sp28;
    f32 sp2C;
    f32 sp30;
    s32 sp38;
    s32 sp3C;
    f32 sp40;
    f32 sp48;
    f32 sp4C;
    f32 sp50;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f0_4;
    f32 temp_f0_5;
    f32 temp_f0_6;
    f32 temp_f0_7;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f5;
    f32 temp_f5_2;
    f32 temp_f5_3;
    f32 temp_f5_4;
    s16 temp_v0;
    s32 temp_a1;
    s32 temp_a2;
    void *temp_s4;
    void *temp_s5;
    void *temp_v0_2;

    temp_s5 = M2C_FIELD(arg0, M2C_UNK **, 8);
    temp_s4 = M2C_FIELD(temp_s5, M2C_UNK **, 0x6C);
    temp_a1 = M2C_FIELD(temp_s4, s32 *, 0x10);
    if (temp_a1 != 1) {
        if (temp_a1 < 2) {
            if (temp_a1 != 0) {
                return;
            }
            temp_f0 = M2C_FIELD(temp_s5, f32 *, 0x1C);
            M2C_FIELD(temp_s4, s32 *, 4) = 0;
            M2C_FIELD(temp_s4, s32 *, 0x10) = 2;
            M2C_FIELD(temp_s4, f32 *, 8) = temp_f0;
            M2C_FIELD(temp_s4, f32 *, 0xC) = temp_f0;
            temp_v0 = M2C_FIELD(temp_s5, s16 *, 0x7A);
            M2C_FIELD(temp_s4, s32 *, 0x14) = (s32) temp_v0;
            if (temp_v0 == 0) {
                M2C_FIELD(temp_s4, s32 *, 0x14) = 0x32;
            }
        } else {
            if (temp_a1 != 2) {
                return;
            }
            temp_f5 = M2C_FIELD(temp_s5, f32 *, 0x1C) + D_80074BC0;
            temp_f2 = *(f32 *)0x202E78;
            M2C_FIELD(temp_s5, f32 *, 0x1C) = temp_f5;
            if ((M2C_FIELD(temp_s4, f32 *, 0xC) + temp_f2) <= temp_f5) {
                temp_f0_2 = M2C_FIELD(temp_s4, f32 *, 0xC) + temp_f2;
                M2C_FIELD(temp_s4, s32 *, 0x10) = 1;
                M2C_FIELD(temp_s5, f32 *, 0x1C) = temp_f0_2;
                M2C_FIELD(temp_s4, f32 *, 0xC) = temp_f0_2;
            }
        }
    } else {
        temp_a2 = M2C_FIELD(temp_s4, s32 *, 4) + M2C_FIELD(&D_80052770, s32 *, 4);
        M2C_FIELD(temp_s4, s32 *, 4) = temp_a2;
        if (M2C_FIELD(temp_s4, s32 *, 0x18) == 0) {
            temp_v0_2 = temp_s5 + 0x34;
            if (((s32) M2C_FIELD(temp_s4, s32 *, 0x14) / 2) < temp_a2) {
                M2C_FIELD(temp_s4, s32 *, 0x18) = temp_a1;
                sp18 = M2C_FIELD(temp_s5, f32 *, 0x24);
                temp_f5_2 = *(f32 *)0x202E80;
                sp1C = M2C_FIELD(temp_s5, f32 *, 0x28) + *(f32 *)0x202E7C;
                temp_f0_3 = M2C_FIELD(temp_s5, f32 *, 0x2C);
                sp38 = 0;
                sp3C = 0;
                sp40 = temp_f5_2;
                sp20 = temp_f0_3;
                temp_f0_4 = M2C_FIELD(temp_v0_2, f32 *, 8) * temp_f5_2;
                sp28 = temp_f0_4;
                temp_f0_5 = M2C_FIELD(temp_v0_2, f32 *, 0x14) * temp_f5_2;
                sp2C = temp_f0_5;
                sp30 = M2C_FIELD(temp_v0_2, f32 *, 0x20) * temp_f5_2;
                sp48 = sp18;
                sp4C = sp1C;
                sp50 = sp20;
                sp18 += temp_f0_4;
                sp1C += temp_f0_5;
                sp20 = temp_f0_3 + sp30;
                func_802A5EC4(&sp18, &sp28, &D_21788C, 0, 2, 0);
                temp_f0_6 = -sp28;
                temp_f5_3 = -sp30;
                sp28 = temp_f0_6;
                sp30 = temp_f5_3;
                sp18 = sp48;
                sp1C = sp4C;
                sp20 = sp50;
                sp18 += temp_f0_6;
                sp1C += sp2C;
                sp20 += temp_f5_3;
                func_802A5EC4(&sp18, &sp28, &D_21788C, 0, 2, 0);
            }
        }
        if (M2C_FIELD(temp_s4, s32 *, 0x14) < M2C_FIELD(temp_s4, s32 *, 4)) {
            M2C_FIELD(temp_s4, s32 *, 0x18) = 0;
            M2C_FIELD(temp_s4, s32 *, 0x10) = 2;
            M2C_FIELD(temp_s4, s32 *, 4) = 0;
            func_80109318(0x1B2, temp_s5 + 0x24, 0);
            temp_f5_4 = M2C_FIELD(temp_s4, f32 *, 8);
            temp_f2_2 = *(f32 *)0x202E84;
            if (temp_f2_2 < temp_f5_4) {
                temp_f0_7 = M2C_FIELD(temp_s4, f32 *, 0xC);
                if (temp_f2_2 < temp_f0_7) {
                    M2C_FIELD(temp_s4, f32 *, 8) = (f32) (temp_f5_4 - temp_f2_2);
                    M2C_FIELD(temp_s4, f32 *, 0xC) = (f32) (temp_f0_7 - temp_f2_2);
                    M2C_FIELD(temp_s5, f32 *, 0x1C) = (f32) (M2C_FIELD(temp_s5, f32 *, 0x1C) - temp_f2_2);
                }
            }
        }
    }
}
