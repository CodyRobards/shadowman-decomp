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
f32 func_8022EBE8(f32);                             /* extern */
f32 func_8022EC3C();                      /* extern */
M2C_UNK func_8023E724(M2C_UNK *, u32, M2C_UNK *, f32 *); /* extern */
void *func_802978E4(f32 *, f32 *, s32);             /* extern */
M2C_UNK func_80299D50(M2C_UNK, f32 *, f32 *, f32, f32, s32); /* extern */
M2C_UNK func_8029B14C(f32 *, f32 *, M2C_UNK, f32, s32); /* extern */
extern M2C_UNK D_80036B1C;
extern u32 D_80036B2C;
extern s32 D_8005E6E8;
extern M2C_UNK D_80075518;
extern s16 D_80075556;
extern s32 D_8007BAB8;
extern s32 D_8007BABC;
extern f32 D_8007BAD0;
extern M2C_UNK D_8007DB88;

/* Warning: Gap in callee-saved word stack region.
 * Saved: [0x48, 0x4c, 0x50, 0x54, 0x58, 0x5c, 0x60, 0x64, 0x68, 0x78, 0x7c, 0x80, 0x84], gap at: 0x6c. */
void func_802A241C(void) {
    s32 sp2C;
    s32 sp30;
    f32 sp18;
    f32 sp1C;
    f32 sp20;
    f32 sp28;
    f32 sp38;
    f32 sp3C;
    f32 sp40;
    M2C_UNK var_a0;
    M2C_UNK var_s0;
    f32 temp_fs0;
    f32 temp_fs0f;
    f32 temp_fs0f_2;
    f32 temp_fs1;
    f32 temp_fs1_2;
    f32 temp_fv0;
    f32 temp_fv0f;
    f32 temp_fv0f_2;
    f32 temp_fv0f_3;
    f32 temp_fv0f_4;
    f32 temp_fv1;
    f32 var_fs0;
    f32 var_fv0;
    s16 temp_s2;
    s32 *var_v0;
    s32 temp_a0;
    s32 temp_ret;
    s32 var_s2;
    u32 *var_s4;
    u32 var_s1;
    u32 var_s1_2;
    void *temp_v0;

    if (D_8007BABC != 9) {
        if (D_8007BABC < 0xA) {
            if (D_8007BABC != 3) {
                return;
            }
            goto block_7;
        }
        if (D_8007BABC != 0xA) {
            return;
        }
        temp_s2 = D_80075556;
        var_s1 = 0;
        if (temp_s2 != 0) {
            temp_fs1 = *(f32 *)0x216044;
            temp_fs0f = *(f32 *)0x216048;
            __repair_rows: {
                if (!(temp_fs1 < func_8022EC3C(*(f32 *)0x21604C))) {
                    var_s1 += 1;
                } else {
                    func_8023E724(&D_80075518, var_s1, &D_80036B1C, &sp28);
                    sp18 = sp28;
                    sp1C = sp2C;
                    sp20 = sp30;
                    sp18 += func_8022EBE8(temp_fs0f);
                    sp1C += func_8022EBE8(temp_fs0f);
                    temp_fv0f = sp20 + func_8022EBE8(temp_fs0f);
                    sp40 = 0.0f;
                    sp38 = 0.0f;
                    sp20 = temp_fv0f;
                    sp3C = func_8022EC3C(*(f32 *)0x216050) + *(f32 *)0x216054;
                    temp_v0 = func_802978E4(&sp28, &sp38, D_8005E6E8);
                    var_s1 += 1;
                    if (temp_v0 != NULL) {
                        M2C_FIELD(temp_v0, f32 *, 0x58) = 0.0f;
                        M2C_FIELD(temp_v0, f32 *, 0x54) = *(f32 *)(f32 *)0x216058;
                    }
                }
            }
if (var_s1 < (u32) temp_s2) goto __repair_rows;
        }
        goto block_34;
    }
block_7:
    temp_fv0 = D_8007BAD0 * *(f32 *)0x216008;
    temp_fv0f_2 = *(f32 *)0x21600C;
    if (temp_fv0f_2 <= temp_fv0) {
        var_s2 = (s32) (temp_fv0 - temp_fv0f_2) | 0x80000000;
        var_s1_2 = 0;
    } else {
        var_s2 = (s32) temp_fv0;
        var_s1_2 = 0;
    }
    if (var_s2 != 0) {
        var_s4 = &D_80036B2C;
        temp_fs0f_2 = *(f32 *)0x216010;
        temp_fs1_2 = *(f32 *)0x216014;
        do {
            func_8023E724(&D_80075518, *var_s4, &D_80036B1C, &sp28);
            sp18 = sp28;
            sp1C = sp2C;
            sp20 = sp30;
            sp18 += func_8022EBE8(temp_fs0f_2);
            sp1C += func_8022EBE8(temp_fs0f_2);
            temp_fv0f_3 = sp20 + func_8022EBE8(temp_fs0f_2);
            sp40 = 0.0f;
            sp38 = 0.0f;
            sp20 = temp_fv0f_3;
            sp3C = func_8022EC3C(*(f32 *)0x216018) + *(f32 *)0x21601C;
            if ((func_80113AD0() % 10) >= 5) {
                func_8029B14C(&sp28, &sp38, 0x3F666666, temp_fs0f_2, 2);
            } else {
                var_s0 = 0xF;
                if (D_8007BAB8 == 1) {
                    var_s0 = 0x2C;
                }
                temp_fs0 = func_8022EC3C(*(f32 *)0x216020, &sp28) + temp_fs1_2;
                func_80299D50(var_s0, &sp28, &sp38, temp_fs0, func_8022EC3C(*(f32 *)0x216024) + temp_fs1_2, 1);
            }
            temp_ret = func_80113AD0();
            temp_a0 = temp_ret / 10;
            if ((temp_ret % 10) >= 9) {
                if (D_8007BAB8 == 1) {
                    var_fs0 = func_8022EC3C(*(f32 *)0x216028, (f32 *) temp_a0) + *(f32 *)0x21602C;
                    var_fv0 = func_8022EC3C(*(f32 *)0x216030);
                    var_a0 = 0x2B;
                } else {
                    var_fs0 = func_8022EC3C(*(f32 *)0x216034, (f32 *) temp_a0) + *(f32 *)0x216038;
                    var_fv0 = func_8022EC3C(*(f32 *)0x21603C);
                    var_a0 = 3;
                }
                func_80299D50(var_a0, &sp28, &sp38, var_fs0, var_fv0 + *(f32 *)0x216040, 1);
            }
            var_s1_2 += 1;
            var_s4 += 4;
        } while (var_s1_2 < (u32) var_s2);
        var_v0 = (s32 *)0x80080000;
    } else {
block_34:
        var_v0 = &D_8007BAB8;
    }
    temp_fv0f_4 = M2C_FIELD(var_v0, f32 *, 0x18);
    temp_fv1 = *(f32 *)0x21605C;
    if (temp_fv0f_4 < temp_fv1) {
        M2C_FIELD(var_v0, f32 *, 0x18) = (f32) (temp_fv0f_4 + M2C_FIELD(&D_8007DB88, f32 *, 4));
    }
    if (temp_fv1 < M2C_FIELD(var_v0, f32 *, 0x18)) {
        M2C_FIELD(var_v0, f32 *, 0x18) = temp_fv1;
    }
}
