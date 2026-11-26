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

s32 func_80108B30(M2C_UNK);                         /* extern */
M2C_UNK func_80109DB4(f32, M2C_UNK);                /* extern */
M2C_UNK func_8023DF7C(M2C_UNK *, M2C_UNK *, M2C_UNK, s16, s32, s32); /* extern */
M2C_UNK func_802401D0(void *, f32 *, M2C_UNK);      /* extern */
M2C_UNK func_80268E6C(M2C_UNK, M2C_UNK);            /* extern */
M2C_UNK func_802A1FCC(f32, M2C_UNK *, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK func_802A52E4(M2C_UNK, M2C_UNK);            /* extern */
M2C_UNK func_802C77B4();                            /* extern */
s32 func_802C7A50();                                /* extern */
s32 func_802C7FF4();                                /* extern */
f32 func_802C9F60(M2C_UNK *);                       /* extern */
f32 func_802CA1E4(M2C_UNK *);                       /* extern */
extern s32 D_8002D420;
extern M2C_UNK D_8002DBD0;
extern M2C_UNK D_80030E40;
extern M2C_UNK D_80044EB0;
extern s32 D_8006A588;
extern s32 D_8006A5B4;
extern M2C_UNK D_80075518;
extern M2C_UNK D_80075568;
extern M2C_UNK D_8007558C;
extern M2C_UNK D_80075598;
extern s32 D_800755F8;

/* Warning: Gap in callee-saved word stack region.
 * Saved: [0x38, 0x3c, 0x40, 0x44, 0x48, 0x58, 0x5c], gap at: 0x4c. */
void func_802C7ABC(void) {
    s32 sp18;
    s32 sp1C;
    f32 sp20;
    f32 sp28;
    f32 sp2C;
    f32 sp30;
    M2C_UNK *temp_a0;
    M2C_UNK *temp_s0;
    M2C_UNK *var_a0;
    M2C_UNK var_a2;
    M2C_UNK var_a2_2;
    f32 temp_fs0;
    f32 temp_fs0f;
    f32 temp_ft0f;
    f32 temp_ft1;
    f32 temp_fv0f;
    f32 temp_fv0f_2;
    f32 temp_fv1;
    s32 var_s1;
    s32 var_s1_2;
    s32 var_s2;
    s32 var_v0;
    void *temp_v0;
    void *temp_v0_2;
    void *var_s0;

    var_s2 = (s32) func_802C9F60(&D_8007558C);
    var_s1 = (s32) func_802CA1E4(&D_8007558C);
    if (M2C_FIELD(&D_8002DBD0, s32 *, 8) != 0) {
        var_s2 = 0;
    }
    if (M2C_FIELD(&D_8002DBD0, s32 *, 0x18) != 0) {
        var_s1 = 0;
    }
    temp_a0 = &D_8007558C - 0x24;
    if ((M2C_FIELD(temp_a0, f32 *, 0x10) < 0.0f) && (D_800755F8 != 0)) {
        func_8023DF7C(temp_a0, &D_80075518, 0x2B, 0xA, 0x32, 2);
    }
    if (M2C_FIELD(&D_80075518, s16 *, 0x2E) >= 0x10) {
        if ((var_s2 == 0) && (var_s1 == 0)) {
            var_a0 = &D_80075568;
            var_a2 = 0x12;
            var_v0 = 0x28;
            goto block_53;
        }
        if (M2C_FIELD(&D_80075518, s16 *, 4) != 0x17) {
            if (M2C_FIELD(&D_80075518, s16 *, 4) == 0x18) {
                if (var_s2 == 0) {
                    var_a0 = &D_80075568;
                    var_a2 = 0x12;
                    var_v0 = 0x28;
                    goto block_53;
                }
                goto block_25;
            }
            if ((M2C_FIELD(&D_80075518, s16 *, 4) == 0x19) && (var_s1 == 0)) {
                var_a0 = &D_80075568;
                var_a2 = 0x12;
                var_v0 = 0x28;
                goto block_53;
            }
            goto block_25;
        }
        if (var_s2 == 0) {
            var_a2_2 = 0x19;
            goto block_18;
        }
        if (var_s1 == 0) {
            var_a2_2 = 0x18;
block_18:
            func_8023DF7C(&D_80075568, &D_80075518, var_a2_2, M2C_FIELD(&D_80075518, s16 *, 0x16), 0x28, 2);
        }
block_25:
        func_802C77B4();
        var_s1_2 = 0;
        if (M2C_FIELD(&D_80044EB0, s16 *, 0x11E) != 0) {
            var_s0 = &D_80044EB0 + 0x108;
            temp_fs0 = *(f32 *)0x21855C;
            temp_fs0f = *(f32 *)0x218560;
loop_27:
            if (M2C_FIELD(var_s0, s32 *, 0x1C) != -1) {
                temp_v0 = M2C_FIELD(var_s0, M2C_UNK **, 0x24);
                if (temp_v0 != NULL) {
                    if (!(M2C_FIELD(temp_v0, u8 *, 1) & 0x20)) {
                        var_s0 += 0xC;
                        goto block_37;
                    }
                    if (M2C_FIELD(&D_80030E40, s32 *, 0x14) & 1) {
                        func_802A52E4(1, 9);
                        func_802A52E4(1, 0xD);
                        func_802A52E4(1, 7);
                        func_802A52E4(1, 0xB);
                        var_s0 += 0xC;
block_37:
                        var_s1_2 += 1;
                        if (var_s1_2 >= 5) {
                            goto block_38;
                        }
                        goto loop_27;
                    }
                    if (func_80108B30(1) == 0) {
                        func_80109DB4(temp_fs0, 0);
                        func_80268E6C(1, -0x3E8);
                    }
                    func_802A1FCC(temp_fs0, &D_80075518, 9, 0);
                    func_802A1FCC(temp_fs0, &D_80075518, 0xD, 0);
                    func_802A1FCC(temp_fs0f, &D_80075518, 7, 0);
                    func_802A1FCC(temp_fs0f, &D_80075518, 0xB, 0);
                    var_a0 = &D_80075568;
                    var_a2 = 0x12;
                    var_v0 = 0x28;
                    goto block_53;
                }
                goto block_38;
            }
            goto block_39;
        }
        goto block_38;
    }
block_38:
block_39:
    if ((D_8002D420 & 1) && (M2C_FIELD(&D_80075518, s16 *, 0x2E) >= 2)) {
        temp_v0_2 = &D_80075598 + 4;
        sp18 = 0;
        sp1C = 0;
        sp20 = *(f32 *)0x218564;
        temp_fv0f = M2C_FIELD(&sp18, f32 *, 4);
        temp_ft0f = M2C_FIELD(&sp18, f32 *, 8);
        temp_s0 = temp_v0_2 - 0x34;
        temp_fv1 = (temp_fv0f * M2C_FIELD(temp_v0_2, f32 *, 4)) + (temp_ft0f * M2C_FIELD(temp_v0_2, f32 *, 8));
        temp_ft1 = (temp_fv0f * M2C_FIELD(temp_v0_2, f32 *, 0x10)) + (temp_ft0f * M2C_FIELD(temp_v0_2, f32 *, 0x14));
        temp_fv0f_2 = (temp_fv0f * M2C_FIELD(temp_v0_2, f32 *, 0x1C)) + (temp_ft0f * M2C_FIELD(temp_v0_2, f32 *, 0x20));
        D_8006A5B4 = 3;
        sp28 = temp_fv1;
        sp2C = temp_ft1;
        sp30 = temp_fv0f_2;
        sp28 = temp_fv1 + M2C_FIELD(temp_s0, f32 *, 0x24);
        sp2C = temp_ft1 + M2C_FIELD(temp_s0, f32 *, 0x28);
        sp30 = temp_fv0f_2 + M2C_FIELD(temp_s0, f32 *, 0x2C);
        func_802401D0(temp_v0_2 - 0x10, &sp28, 0x3F800000);
        if (D_8006A588 == 0) {
            if (func_802C7FF4() != 0) {
                var_a0 = temp_s0;
                if (func_802C7A50() != 0) {
                    var_a2 = 0x21;
                    goto block_52;
                }
            }
        } else if ((func_802C7FF4() != 0) && (func_802C7A50() != 0)) {
            var_a0 = temp_s0;
            if (M2C_FIELD(&D_8002DBD0, s32 *, 8) != 0) {
                var_a2 = 0x4C;
            } else if (M2C_FIELD(&D_8002DBD0, s32 *, 0x18) != 0) {
                var_a2 = 0x4B;
            } else {
                var_a0 = temp_s0;
                var_a2 = 0x1B;
            }
block_52:
            var_v0 = 0x1E;
block_53:
            func_8023DF7C(var_a0, &D_80075518, var_a2, 0xA, var_v0, 2);
        }
    }
}
