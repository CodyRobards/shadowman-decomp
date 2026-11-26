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

M2C_UNK func_8023DF7C(M2C_UNK *, M2C_UNK *, M2C_UNK, M2C_UNK, s32, s32); /* extern */
M2C_UNK func_802403D4(f32 *, f32 *, f32);           /* extern */
f32 func_802C880C(s32);                             /* extern */
extern M2C_UNK D_8002DBD0;
extern M2C_UNK D_80044EB0;
extern s32 D_80061A10;
extern M2C_UNK D_8006A510;
extern s32 D_8006A5B4;
extern M2C_UNK D_80075518;
extern s16 D_8007553A;
extern M2C_UNK D_80075568;

void func_802BBAEC(void) {
    f32 sp18;
    f32 sp1C;
    f32 sp20;
    f32 sp28;
    f32 sp2C;
    f32 sp30;
    M2C_UNK var_a2;
    f32 temp_fs0;
    f32 temp_ft0;
    f32 temp_ft1;
    f32 temp_ft1f;
    f32 temp_fv0;
    f32 temp_fv0f;
    f32 temp_fv1;
    f32 temp_fv1_2;
    f32 temp_fv1f;
    void *temp_v0;

    if ((M2C_FIELD(&D_80044EB0, s32 *, 0xB0) != 0) && (M2C_FIELD(&D_80044EB0, s16 *, 0xC6) != 0) && ((M2C_FIELD(&D_8002DBD0, s32 *, 0x18) == 0) || (M2C_FIELD(&D_8002DBD0, s32 *, 8) == 0))) {
        sp18 = M2C_FIELD(&D_80075568, f32 *, 0x24);
        sp1C = M2C_FIELD(&D_80075568, f32 *, 0x28);
        sp20 = M2C_FIELD(&D_80075568, f32 *, 0x2C);
        temp_fs0 = *(f32 *)0x217FE8;
        sp1C += *(f32 *)0x217FE4;
        sp20 += temp_fs0;
        sp18 += temp_fs0;
        func_802403D4(&D_80075568 + 0x24, &sp18, temp_fs0);
        if (M2C_FIELD(&D_8006A510, s32 *, 0x78) == 0) {
            temp_ft1f = *(f32 *)0x217FEC;
            temp_v0 = &D_80075568 + 0x34;
            sp18 = 0.0f;
            sp1C = temp_ft1f;
            sp20 = *(f32 *)0x217FF0;
            temp_fv1 = M2C_FIELD(&sp18, f32 *, 4);
            temp_ft1 = M2C_FIELD(&sp18, f32 *, 8);
            temp_fv1f = (temp_fv1 * M2C_FIELD(temp_v0, f32 *, 4)) + (temp_ft1 * M2C_FIELD(temp_v0, f32 *, 8));
            temp_fv0f = (temp_fv1 * M2C_FIELD(temp_v0, f32 *, 0x10)) + (temp_ft1 * M2C_FIELD(temp_v0, f32 *, 0x14));
            temp_fv1_2 = (temp_fv1 * M2C_FIELD(temp_v0, f32 *, 0x1C)) + (temp_ft1 * M2C_FIELD(temp_v0, f32 *, 0x20));
            sp28 = temp_fv1f;
            sp2C = temp_fv0f;
            sp30 = temp_fv1_2;
            temp_ft0 = sp18;
            sp28 = temp_fv1f + M2C_FIELD(&D_80075568, f32 *, 0x24);
            sp2C = temp_fv0f + M2C_FIELD(&D_80075568, f32 *, 0x28);
            sp30 = temp_fv1_2 + M2C_FIELD(&D_80075568, f32 *, 0x2C);
            sp18 = M2C_FIELD(&D_80075568, f32 *, 0x24);
            sp1C = M2C_FIELD(&D_80075568, f32 *, 0x28);
            sp20 = M2C_FIELD(&D_80075568, f32 *, 0x2C);
            D_8006A5B4 = 3;
            M2C_FIELD(&D_80075568, f32 *, 0x10) = temp_ft0;
            sp1C += temp_ft1f;
            func_802403D4(&sp18, &sp28, temp_fs0);
            D_80061A10 = M2C_FIELD(&D_8006A510, s32 *, 0x8C);
            if (M2C_FIELD(&D_8006A510, s32 *, 0x90) != 0) {
                if (M2C_FIELD(&D_8006A510, s32 *, 0x78) != 0) {
                    temp_fv0 = func_802C880C(M2C_FIELD(&D_8006A510, s32 *, 0x90));
                    M2C_FIELD(&D_80075568, f32 *, 0x1C) = temp_fv0;
                    if (M2C_FIELD(&D_8006A510, M2C_UNK **, 0x98) != NULL) {
                        if (M2C_FIELD(M2C_FIELD(&D_8006A510, M2C_UNK **, 0x98), s32 *, 0x18) == 2) {
                            M2C_FIELD(&D_80075568, f32 *, 0x1C) = (f32) (temp_fv0 + M2C_FIELD(M2C_FIELD(M2C_FIELD(&D_8006A510, M2C_UNK **, 0x98), M2C_UNK **, 8), f32 *, 0x1C));
                        }
                    }
                    if (M2C_FIELD(&D_8002DBD0, s32 *, 8) == 0) {
                        if (M2C_FIELD(&D_8002DBD0, s32 *, 0x18) == 0) {
                            var_a2 = 0x17;
                        } else {
                            var_a2 = 0x18;
                        }
                        goto block_17;
                    }
                    if (M2C_FIELD(&D_8002DBD0, s32 *, 0x18) == 0) {
                        var_a2 = 0x19;
block_17:
                        func_8023DF7C(&D_80075568, &D_80075518, var_a2, 0xA, 0x28, 2);
                    }
                } else {
                    goto block_19;
                }
            } else {
                goto block_19;
            }
        } else {
block_19:
            D_8007553A = 0x4A;
        }
    }
}
