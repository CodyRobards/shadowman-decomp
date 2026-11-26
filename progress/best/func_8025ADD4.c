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

f32 func_801132A0(f32);                             /* extern */
s32 func_80113AD0();                             /* extern */
f32 func_80113BE0(f32, s32 *, M2C_UNK);             /* extern */
M2C_UNK func_8011BA20(f32 *, M2C_UNK, M2C_UNK);     /* extern */
f32 func_8022EBE8();                        /* extern */
f32 func_8022EC3C();                        /* extern */
s32 func_8026E2F4(M2C_UNK, s32 *, M2C_UNK);         /* extern */
void *func_80299D50(M2C_UNK, f32 *, f32 *, f32, f32, s32); /* extern */
extern M2C_UNK D_2039A8;
extern M2C_UNK D_80052770;

/* Warning: Gap in callee-saved word stack region.
 * Saved: [0x48, 0x4c, 0x50, 0x54, 0x58, 0x68, 0x6c, 0x70, 0x74], gap at: 0x5c. */
void func_8025ADD4(void *arg0) {
    s32 sp18;
    s32 sp1C;
    s32 sp20;
    s32 sp24;
    f32 sp28;
    f32 sp2C;
    f32 sp30;
    f32 sp38;
    f32 sp3C;
    f32 sp40;
    f32 temp_fs0;
    f32 temp_fs0_2;
    f32 temp_fs0_3;
    f32 temp_fs0f;
    f32 temp_fs0f_2;
    f32 temp_fs1;
    f32 temp_fv0;
    f32 temp_fv0_2;
    f32 temp_fv0f;
    f32 var_fs0;
    s32 temp_a0;
    s32 temp_ret;
    s32 temp_v1;
    s32 temp_v1_2;
    s32 temp_v1_3;
    s32 var_v0;
    s32 var_v0_2;
    u16 temp_a0_2;
    void *temp_s0;
    void *temp_s1;

    sp18 = M2C_FIELD(&D_2039A8, s32 *, 0);
    sp1C = M2C_FIELD(&D_2039A8, s32 *, 4);
    sp20 = M2C_FIELD(&D_2039A8, s32 *, 8);
    sp24 = M2C_FIELD(&D_2039A8, s32 *, 0xC);
    temp_s1 = M2C_FIELD(arg0, M2C_UNK **, 8);
    temp_s0 = M2C_FIELD(temp_s1, M2C_UNK **, 0x6C);
    temp_v1 = M2C_FIELD(temp_s0, s32 *, 0);
    if (temp_v1 != 1) {
        if (temp_v1 >= 2) {
            if (temp_v1 != 2) {
                return;
            }
            temp_v1_2 = M2C_FIELD(temp_s0, s32 *, 4);
            if (temp_v1_2 > 0) {
                M2C_FIELD(temp_s0, s32 *, 4) = (s32) (temp_v1_2 - M2C_FIELD(&D_80052770, s32 *, 4));
            } else {
                var_v0 = M2C_FIELD(&D_80052770, s32 *, 4);
                if (var_v0 != 0) {
                    __repair_rows: {
                        temp_fv0 = M2C_FIELD(temp_s0, f32 *, 8);
                        if (temp_fv0 < *(f32 *)0x2039B8) {
                            M2C_FIELD(temp_s0, f32 *, 8) = (f32) (temp_fv0 + *(f32 *)0x2039BC);
                        }
                        var_v0 -= 1;
                        M2C_FIELD(temp_s0, f32 *, 0x10) = (f32) (M2C_FIELD(temp_s0, f32 *, 0x10) - M2C_FIELD(temp_s0, f32 *, 8));
                    }
if (var_v0 != 0) goto __repair_rows;
                }
            }
            if (M2C_FIELD(temp_s0, f32 *, 0x10) < (f32) -((0xC7 - M2C_FIELD(arg0, s16 *, 0x14)) * 0x708)) {
                M2C_FIELD(temp_s0, s32 *, 0) = 3;
            }
            M2C_FIELD(temp_s0, f32 *, 0x18) = (f32) (M2C_FIELD(temp_s0, f32 *, 0x18) + *(f32 *)0x2039C0);
            M2C_FIELD(temp_s1, f32 *, 0x24) = (f32) M2C_FIELD(temp_s0, f32 *, 0xC);
            M2C_FIELD(temp_s1, f32 *, 0x28) = (f32) M2C_FIELD(temp_s0, f32 *, 0x10);
            M2C_FIELD(temp_s1, f32 *, 0x2C) = (f32) M2C_FIELD(temp_s0, f32 *, 0x14);
            temp_fs0f = *(f32 *)0x2039C4;
            M2C_FIELD(temp_s1, f32 *, 0x28) = (f32) (M2C_FIELD(temp_s1, f32 *, 0x28) + (func_80113BE0(M2C_FIELD(temp_s0, f32 *, 0x18), &sp18, 1) * temp_fs0f));
            M2C_FIELD(temp_s1, f32 *, 0x24) = (f32) (M2C_FIELD(temp_s1, f32 *, 0x24) + (func_801132A0(2.0f * M2C_FIELD(temp_s0, f32 *, 0x18)) * *(f32 *)0x2039C8));
            if (((u32) ((u16) M2C_FIELD(arg0, s16 *, 0x14) - 0xC4) < 4U) && (M2C_FIELD(temp_s1, s8 *, 0x71) == 0)) {
                func_8011BA20(&sp28, 0, 0xC);
                sp38 = M2C_FIELD(temp_s1, f32 *, 0x24);
                sp3C = M2C_FIELD(temp_s1, f32 *, 0x28);
                sp40 = M2C_FIELD(temp_s1, f32 *, 0x2C);
                temp_ret = func_80113AD0();
                sp38 += (f32) ((temp_ret % 6000) - 0xBB8);
                temp_fv0_2 = *(f32 *)0x2039CC;
                var_fs0 = (f32) (0x251C - ((M2C_FIELD(arg0, s16 *, 0x14) - 0xC4) * 0x708));
                if (var_fs0 < temp_fv0_2) {
                    var_fs0 = temp_fv0_2;
                }
                sp3C = (f32) ((func_80113AD0(temp_ret / 6000) % (s32) (var_fs0 - *(f32 *)0x2039D0)) + 0xBB8);
                var_v0_2 = func_80113AD0();
                temp_a0 = var_v0_2;
                if (temp_a0 < 0) {
                    var_v0_2 = temp_a0 + 0xF;
                }
                temp_v1_3 = temp_a0 - ((var_v0_2 >> 4) * 0x10);
                if (temp_v1_3 >= 6) {
                    if (temp_v1_3 < 0xA) {
                        temp_fs1 = *(f32 *)0x2039D4;
                        sp38 += func_8022EBE8(temp_fs0f, temp_a0);
                        temp_fs0f_2 = *(f32 *)0x2039D8;
                        temp_fv0f = sp40 + func_8022EBE8(temp_fs0f);
                        sp30 = 0.0f;
                        sp28 = 0.0f;
                        sp40 = temp_fv0f;
                        sp2C = func_8022EC3C(temp_fs1);
                        temp_fs0 = func_8022EC3C(temp_fs0f_2) + *(f32 *)0x2039DC;
                        M2C_FIELD(func_80299D50(0x2C, &sp38, &sp28, temp_fs0, func_8022EC3C(*(f32 *)0x2039E0) + *(f32 *)0x2039E4, 1), s16 *, 0x70) = -1;
                        sp2C = func_8022EC3C(temp_fs1);
                        temp_fs0_2 = func_8022EC3C(temp_fs0f_2) + *(f32 *)0x2039E8;
                        M2C_FIELD(func_80299D50(0xF, &sp38, &sp28, temp_fs0_2, func_8022EC3C(*(f32 *)0x2039EC) + *(f32 *)0x2039F0, 1), s16 *, 0x70) = -1;
                        return;
                    }
                    if (temp_v1_3 < 0xE) {
                        sp30 = 0.0f;
                        sp2C = 0.0f;
                        sp28 = 0.0f;
                        temp_fs0_3 = func_8022EC3C(*(f32 *)0x2039F4, temp_a0) + *(f32 *)0x2039F8;
                        M2C_FIELD(func_80299D50(0x2D, &sp38, &sp28, temp_fs0_3, func_8022EC3C(*(f32 *)0x2039FC) + *(f32 *)0x203A00, 1), s16 *, 0x70) = -1;
                    }
                }
            }
        } else {
            if (temp_v1 != 0) {
                return;
            }
            temp_a0_2 = (u16) M2C_FIELD(arg0, s16 *, 0x14);
            if ((u32) (temp_a0_2 - 0xC4) >= 4U) {
                M2C_FIELD(temp_s0, s32 *, 0) = 3;
                return;
            }
            M2C_FIELD(temp_s0, s32 *, 0) = 1;
            M2C_FIELD(temp_s0, s32 *, 4) = (s32) M2C_FIELD((((s32) (temp_a0_2 << 0x10) >> 0xE) + &sp18), s32 *, -0x310);
        }
    } else if (func_8026E2F4(0x8E, &sp18, 1) != 0) {
        M2C_FIELD(temp_s0, s32 *, 0) = 2;
        M2C_FIELD(temp_s0, f32 *, 8) = 0.0f;
        M2C_FIELD(temp_s0, f32 *, 0x18) = 0.0f;
        M2C_FIELD(temp_s0, f32 *, 0xC) = (f32) M2C_FIELD(temp_s1, f32 *, 0x24);
        M2C_FIELD(temp_s0, f32 *, 0x10) = (f32) M2C_FIELD(temp_s1, f32 *, 0x28);
        M2C_FIELD(temp_s0, f32 *, 0x14) = (f32) M2C_FIELD(temp_s1, f32 *, 0x2C);
    }
}
