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

M2C_UNK func_80234B70(f32, f32 *, M2C_UNK *, u16 *, void *); /* extern */
f32 func_802BAAF8(f32 *, f32 *, f32);               /* extern */
M2C_UNK func_802BAC20(f32, f32);                    /* extern */
extern s32 D_8002D420;
extern M2C_UNK D_80044EB0;
extern M2C_UNK D_80045068;
extern void *D_80045404;
extern M2C_UNK D_8005EA30;
extern void *D_80061A10;
extern M2C_UNK D_80075518;
extern s16 D_80075546;
extern M2C_UNK D_80075568;
extern M2C_UNK D_8007BDA8;
extern M2C_UNK D_8007BE08;

void func_802BAF28(f32 arg0, u16 *arg2, void *arg3) {
    f32 sp10;
    f32 sp14;
    f32 sp18;
    f32 sp20;
    f32 sp24;
    f32 sp28;
    f32 sp30;
    f32 sp34;
    f32 sp38;
    f32 sp40;
    f32 sp44;
    f32 sp48;
    M2C_UNK *var_t1;
    M2C_UNK *var_t2;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f20;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 temp_f5;
    f32 temp_f8;
    f32 temp_f8_2;
    f32 temp_f9;
    f32 temp_f9_2;
    f32 temp_f9_3;
    f32 var_f12;
    f32 var_f12_2;
    f32 var_f14;
    f32 var_f8;
    f64 var_f0;
    s32 temp_a0_2;
    s32 var_a1;
    s32 var_t3;
    s32 var_t4;
    u16 *var_a0;
    u16 *var_a2;
    u8 temp_v1_2;
    void *temp_a0;
    void *temp_v0;
    void *temp_v0_2;
    void *temp_v0_3;
    void *temp_v0_4;
    void *temp_v1;
    void *temp_v1_3;
    void *var_a3;

    var_f12 = arg0;
    var_a2 = arg2;
    var_a3 = arg3;
    if ((M2C_FIELD(D_80045404, s16 *, 0x16) != 0) && (M2C_FIELD(D_80045404, s32 *, 0) != 0) && (M2C_FIELD(((M2C_FIELD(&D_80075518, s16 *, 4) * 0x38) + M2C_FIELD(&D_80075518, s32 *, 0x30)), u16 *, 4) & 1) && ((var_t4 = 0, (M2C_FIELD(D_80045404, s16 *, 0x176) == 0)) || (M2C_FIELD(D_80045404, s32 *, 0x160) == 0))) {
loop_6:
        if (var_t4 != 0) {
            var_t2 = &D_80044EB0;
        } else {
            var_t2 = &D_80045068;
        }
        var_t3 = 0;
        var_t1 = var_t2;
loop_10:
        if ((M2C_FIELD(var_t2, s16 *, 0x16) != 0) && (M2C_FIELD(var_t2, s32 *, 0) != 0)) {
            temp_v1 = M2C_FIELD(var_t1, M2C_UNK **, 0x1C);
            if (temp_v1 != (void *)-1) {
                var_a3 = M2C_FIELD(var_t1, M2C_UNK **, 0x24);
                if (var_a3 != NULL) {
                    D_80061A10 = temp_v1;
                    temp_a0 = M2C_FIELD(temp_v1, s32 *, 0x1C) + (M2C_FIELD(var_a3, u16 *, 8) * 0x10);
                    if (temp_a0 != NULL) {
                        temp_v0 = M2C_FIELD(var_t1, M2C_UNK **, 0x20);
                        if (temp_v0 != NULL) {
                            temp_v0_2 = M2C_FIELD(temp_v0, M2C_UNK **, 0x88);
                            if (temp_v0_2 == NULL) {
                                var_f0 = (f64) M2C_FIELD(temp_a0, f32 *, 4);
                                goto block_20;
                            }
                            if (M2C_FIELD(temp_v0_2, s16 *, 0x14) != 5) {
                                temp_f9 = M2C_FIELD(temp_a0, f32 *, 0);
                                sp30 = temp_f9;
                                temp_f5 = M2C_FIELD(temp_a0, f32 *, 4);
                                sp34 = temp_f5;
                                temp_f4 = M2C_FIELD(temp_a0, f32 *, 8);
                                sp38 = temp_f4;
                                temp_v0_3 = M2C_FIELD(var_t1, M2C_UNK **, 0x20);
                                temp_v0_4 = temp_v0_3 + 0x34;
                                sp40 = (temp_f9 * M2C_FIELD(temp_v0_3, f32 *, 0x34)) + (temp_f5 * M2C_FIELD(temp_v0_4, f32 *, 4)) + (temp_f4 * M2C_FIELD(temp_v0_4, f32 *, 8));
                                temp_f2 = (temp_f9 * M2C_FIELD(temp_v0_4, f32 *, 0xC)) + (temp_f5 * M2C_FIELD(temp_v0_4, f32 *, 0x10)) + (temp_f4 * M2C_FIELD(temp_v0_4, f32 *, 0x14));
                                sp44 = temp_f2;
                                sp48 = (temp_f9 * M2C_FIELD(temp_v0_4, f32 *, 0x18)) + (temp_f5 * M2C_FIELD(temp_v0_4, f32 *, 0x1C)) + (temp_f4 * M2C_FIELD(temp_v0_4, f32 *, 0x20));
                                var_f0 = (f64) temp_f2;
block_20:
                                var_a1 = 1;
                                if (fabs(var_f0) < *(f64 *)0x217F68) {
                                    var_a2 = M2C_FIELD(D_80061A10, s32 *, 0x20) + (M2C_FIELD(var_a3, u16 *, 6) * 6);
                                    temp_a0_2 = M2C_FIELD(D_80061A10, s32 *, 0x18);
                                    temp_v1_2 = M2C_FIELD(var_a3, u8 *, 0);
                                    var_f12 = (f32) M2C_FIELD(((*var_a2 * 6) + temp_a0_2), s16 *, 2);
                                    if ((s32) temp_v1_2 > 1) {
                                        var_a3 = (void *) temp_v1_2;
                                        var_a0 = var_a2 + 6;
                                        do {
                                            temp_f0 = (f32) M2C_FIELD(((*var_a0 * 6) + temp_a0_2), s16 *, 2);
                                            if (var_f12 < temp_f0) {
                                                var_f12 = temp_f0;
                                            }
                                            var_a1 += 1;
                                            var_a0 += 6;
                                        } while (var_a1 < (s32) var_a3);
                                    }
                                    temp_v1_3 = M2C_FIELD(var_t1, M2C_UNK **, 0x20);
                                    temp_f8 = var_f12 - (M2C_FIELD(&D_80075568, f32 *, 0x28) - *(f32 *)0x217F70);
                                    if (M2C_FIELD(temp_v1_3, M2C_UNK **, 0x88) != NULL) {
                                        var_f8 = temp_f8 + M2C_FIELD(temp_v1_3, f32 *, 0x28);
                                    } else {
                                        var_f8 = temp_f8 + M2C_FIELD(&D_8005EA30, f32 *, 4);
                                    }
                                    var_t3 += 1;
                                    if (var_f8 < *(f32 *)0x217F74) {
                                        var_f14 = *(f32 *)0x217F60 * *(f32 *)0x217F78;
                                        var_f12_2 = var_f8 + *(f32 *)0x217F7C;
                                        goto block_43;
                                    }
                                    goto block_32;
                                }
                                goto block_31;
                            }
                            goto block_31;
                        }
                    }
                    goto block_31;
                }
            }
            goto block_33;
        }
block_31:
        var_t3 += 1;
block_32:
        var_t1 += 3;
        if (var_t3 >= 5) {
block_33:
            var_t4 += 1;
            if (var_t4 >= 2) {
                if (!(D_8002D420 & 2) && ((temp_f2_2 = (M2C_FIELD(&D_80075568, f32 *, 0xC) * M2C_FIELD(&D_80075568, f32 *, 0xC)) + (M2C_FIELD(&D_80075568, f32 *, 0x14) * M2C_FIELD(&D_80075568, f32 *, 0x14)), temp_f9_2 = (M2C_FIELD(&D_8007BDA8, f32 *, 0) * M2C_FIELD(&D_8007BDA8, f32 *, 0)) + (M2C_FIELD(&D_8007BDA8, f32 *, 8) * M2C_FIELD(&D_8007BDA8, f32 *, 8)), ((temp_f2_2 * *(f32 *)0x217F80) < temp_f9_2)) || (temp_f9_2 < *(f32 *)0x217F84)) && ((temp_f4_2 = *(f32 *)0x217F88, !(temp_f9_2 < temp_f4_2)) || (D_80075546 >= 5)) && !(*(f32 *)0x217F8C < temp_f2_2) && !(temp_f4_2 < ((M2C_FIELD(&D_8007BE08, f32 *, 0) * M2C_FIELD(&D_8007BE08, f32 *, 0)) + (M2C_FIELD(&D_8007BE08, f32 *, 4) * M2C_FIELD(&D_8007BE08, f32 *, 4)) + (M2C_FIELD(&D_8007BE08, f32 *, 8) * M2C_FIELD(&D_8007BE08, f32 *, 8))))) {
                    sp10 = M2C_FIELD(&D_80075568, f32 *, 0x24);
                    sp18 = M2C_FIELD(&D_80075568, f32 *, 0x2C);
                    sp14 = M2C_FIELD(&D_80075568, f32 *, 0x28) - *(f32 *)0x217F90;
                    sp20 = M2C_FIELD(&D_80075568, f32 *, 0xC);
                    sp24 = M2C_FIELD(&D_80075568, f32 *, 0x10);
                    sp28 = M2C_FIELD(&D_80075568, f32 *, 0x14);
                    func_80234B70(var_f12, &sp20, &D_80075568, var_a2, var_a3);
                    temp_f0_2 = *(f32 *)0x217F94;
                    temp_f9_3 = sp20 * temp_f0_2;
                    temp_f2_3 = sp24 * temp_f0_2;
                    temp_f20 = *(f32 *)0x217F98;
                    temp_f8_2 = sp28 * temp_f0_2;
                    sp20 = temp_f9_3;
                    sp24 = temp_f2_3;
                    sp28 = temp_f8_2;
                    sp20 = temp_f9_3 + sp10;
                    sp24 = temp_f2_3 + sp14;
                    sp28 = temp_f8_2 + sp18;
                    var_f12_2 = temp_f20;
                    if (func_802BAAF8(&sp10, &sp20, temp_f20) == 0.0f) {
                        var_f14 = *(f32 *)0x217F9C;
block_43:
                        func_802BAC20(var_f12_2, var_f14);
                    }
                }
            } else {
                goto loop_6;
            }
        } else {
            goto loop_10;
        }
    }
}
