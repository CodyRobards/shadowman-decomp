/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */
#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_BITS_F32(expr) (m2c_bits = (u32)(expr), *(f32 *)&m2c_bits)
extern u32 m2c_bits;
#define M2C_PTR_FROM_F32(type, expr) ((type)(m2c_fbits = (expr), *(u32 *)&m2c_fbits))
extern f32 m2c_fbits;
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

M2C_UNK func_8022B090();                            /* extern */
M2C_UNK func_8022B588(M2C_UNK *);              /* extern */
M2C_UNK func_8022DDD0(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, s32); /* extern */
s32 func_8022DEA0();                                /* extern */
M2C_UNK func_8023DF7C(M2C_UNK *, M2C_UNK *, M2C_UNK, M2C_UNK, s32, s32); /* extern */
extern M2C_UNK D_2180B8;
extern M2C_UNK D_80045438;
extern f32 D_80045440;
extern s32 D_8005E9CC;
extern void *D_8005EA2C;
extern f32 *D_800619D8;
extern s32 D_80074BB0;
extern M2C_UNK D_80075518;
extern M2C_UNK D_80075568;
extern void *D_800755CC;
extern u8 D_80075F21;
extern s32 D_8007BE00;
extern M2C_UNK D_8007BEA8;
extern M2C_UNK D_8007DC30;

typedef struct {
    s32 m0;
    s32 m4;
    s32 m8;
    s32 mC;
} Rec_func_802BCE2C_var_a0;
typedef struct {
    s32 m0;
    s32 m4;
    s32 m8;
    s32 mC;
} Rec_func_802BCE2C_var_a1;
typedef struct {
    char pad0[0x32];
    u16 m32;
} Rec_func_802BCE2C_D_800755CC;
typedef struct {
    char pad0[0x4];
    f32 m4;
    f32 m8;
    f32 mC;
    f32 m10;
    f32 m14;
    f32 m18;
    f32 m1C;
    f32 m20;
    f32 m24;
    f32 m28;
    f32 m2C;
} Rec_func_802BCE2C_temp_v1;
typedef struct {
    char pad0[0x3C];
    f32 m3C;
    char pad40[0xC4];
    f32 m104;
} Rec_func_802BCE2C_D_8005EA2C;
typedef struct {
    s32 m0;
    char pad4[0x3];
    u8 m7;
} Rec_func_802BCE2C_temp_v0;

void func_802BCE2C(void) {
    s32 __repair_store_0;
    s32 __repair_store_1;
    s32 __repair_store_2;
    s32 __repair_store_3;
    char sp18[0x58];
    f32 sp70[3];
    f32 sp80[3];
    M2C_UNK *var_a0;
    M2C_UNK *var_a1;
    f32 *var_a0_2;
    f32 *var_v0;
    f32 *var_v1;
    f32 temp_ft1;
    f32 temp_ft2f;
    f32 temp_fv0;
    f32 temp_fv0_2;
    f32 temp_fv0f;
    f32 temp_fv1;
    f32 temp_fv1_2;
    f32 temp_fv1_3;
    f32 temp_fv1f;
    f32 temp_fv1f_2;
    s32 temp_a1;
    s32 var_a1_2;
    s32 var_a2;
    s32 var_s1;
    s32 var_v1_2;
    s32 temp_s2;
    void *temp_v0;
    void *temp_v1;

    var_a1 = sp18;
    var_a0 = &D_2180B8;
    do {
        __repair_store_0 = (s32) (((Rec_func_802BCE2C_var_a0 *) var_a0)->m0);
        __repair_store_1 = (s32) (((Rec_func_802BCE2C_var_a0 *) var_a0)->m4);
        __repair_store_2 = (s32) (((Rec_func_802BCE2C_var_a0 *) var_a0)->m8);
        __repair_store_3 = (s32) (((Rec_func_802BCE2C_var_a0 *) var_a0)->mC);
        (((Rec_func_802BCE2C_var_a1 *) var_a1)->m0) = __repair_store_0;
        (((Rec_func_802BCE2C_var_a1 *) var_a1)->m4) = __repair_store_1;
        (((Rec_func_802BCE2C_var_a1 *) var_a1)->m8) = __repair_store_2;
        (((Rec_func_802BCE2C_var_a1 *) var_a1)->mC) = __repair_store_3;
        var_a0 += 0x10;
        var_a1 += 0x10;
    } while (var_a0 != (&D_2180B8 + 0x14));
    temp_fv0 = M2C_FIELD(&D_80045438, f32 *, 4) * sqrtf(D_80045440) * D_80074BC0;
    (((Rec_func_802BCE2C_var_a1 *) var_a1)->m0) = (s32) (((Rec_func_802BCE2C_var_a0 *) var_a0)->m0);
    (((Rec_func_802BCE2C_var_a1 *) var_a1)->m4) = (s32) (((Rec_func_802BCE2C_var_a0 *) var_a0)->m4);
    temp_ft2f = D_80045440 + temp_fv0;
    D_80045440 = temp_ft2f;
    temp_v1 = D_8005EA2C + 0x3C;
    temp_s2 = (((Rec_func_802BCE2C_D_800755CC *) D_800755CC)->m32);
    temp_fv1f = (M2C_FIELD(&D_8007BEA8, f32 *, 0) * (((Rec_func_802BCE2C_temp_v1 *) temp_v1)->mC)) + (M2C_FIELD(&D_8007BEA8, f32 *, 4) * (((Rec_func_802BCE2C_temp_v1 *) temp_v1)->m10)) + (M2C_FIELD(&D_8007BEA8, f32 *, 8) * (((Rec_func_802BCE2C_temp_v1 *) temp_v1)->m14)) + (((Rec_func_802BCE2C_temp_v1 *) temp_v1)->m28);
    sp70[1] = temp_fv1f;
    sp70[2] = (M2C_FIELD(&D_8007BEA8, f32 *, 0) * (((Rec_func_802BCE2C_temp_v1 *) temp_v1)->m18)) + (M2C_FIELD(&D_8007BEA8, f32 *, 4) * (((Rec_func_802BCE2C_temp_v1 *) temp_v1)->m1C)) + (M2C_FIELD(&D_8007BEA8, f32 *, 8) * (((Rec_func_802BCE2C_temp_v1 *) temp_v1)->m20)) + (((Rec_func_802BCE2C_temp_v1 *) temp_v1)->m2C);
    var_a1_2 = 0;
    var_a2 = 0;
    var_s1 = 0;
    var_a0_2 = D_800619D8;
    sp70[0] = (M2C_FIELD(&D_8007BEA8, f32 *, 0) * (((Rec_func_802BCE2C_D_8005EA2C *) D_8005EA2C)->m3C)) + (M2C_FIELD(&D_8007BEA8, f32 *, 4) * (((Rec_func_802BCE2C_temp_v1 *) temp_v1)->m4)) + (M2C_FIELD(&D_8007BEA8, f32 *, 8) * (((Rec_func_802BCE2C_temp_v1 *) temp_v1)->m8)) + (((Rec_func_802BCE2C_temp_v1 *) temp_v1)->m24);
    sp70[1] = temp_fv1f * (((Rec_func_802BCE2C_D_8005EA2C *) D_8005EA2C)->m104);
    if (temp_s2 != 0) {
        var_v1 = var_a0_2 + 8;
        temp_ft1 = *(f32 *)0x218110;
        loop_1: {
            temp_fv1f_2 = (*var_a0_2 - sp70[0]) * temp_ft1;
            sp80[0] = temp_fv1f_2;
            sp80[1] = (M2C_FIELD(var_v1, f32 *, -4) - sp70[1]) * temp_ft1;
            temp_fv0_2 = (M2C_FIELD(var_v1, f32 *, 0) - sp70[2]) * temp_ft1;
            temp_fv1 = (temp_fv1f_2 * temp_fv1f_2) + (temp_fv0_2 * temp_fv0_2);
            sp80[2] = temp_fv0_2;
            if (temp_fv1 < temp_ft2f) {
                if (temp_fv1 < (temp_ft2f - *(f32 *)0x218114)) {
                    *var_a0_2 = sp70[0];
                    M2C_FIELD(var_v1, f32 *, -4) = sp70[1];
                    var_a2 += 1;
                    M2C_FIELD(var_v1, f32 *, 0) = sp70[2];
                } else {
                    temp_fv1_2 = (*(f32 *)0x21811C - ((temp_ft2f - temp_fv1) * *(f32 *)0x218118)) * *(f32 *)0x218120;
                    *var_a0_2 = sp70[0] + (temp_fv1_2 * temp_fv1f_2);
                    M2C_FIELD(var_v1, f32 *, -4) = (f32) (sp70[1] + (temp_fv1_2 * sp80[1]));
                    M2C_FIELD(var_v1, f32 *, 0) = sp70[2] + (temp_fv1_2 * sp80[2]);
                }
            } else {
                var_s1 += 1;
            }
            var_a1_2 += 1;
            var_v1 += 0x10;
            var_a0_2 += 0x10;
        } if (var_a1_2 < (s32) temp_s2) { goto loop_1; }
    }
    var_v0 = &D_80045438 + 4;
    if (!(*(f32 *)0x218124 < D_80045440)) {
        if (var_a2 == temp_s2) {
            var_v0 = &D_80045438 + 4;
            goto block_15;
        }
    } else {
block_15:
        if (*var_v0 == *(f32 *)0x218128) {
            if (M2C_FIELD(&D_80075518, s16 *, 4) == 0x3A) {
                func_8022DDD0(4, 0x32, 0, 0, 0);
            }
            func_8023DF7C(&D_80075568, &D_80075518, 0, 0xA, 0, 2);
            if (!(func_8022DEA0() & 0xFF)) {
                var_v1_2 = D_8007BE00;
                if ((D_80074BB0 == 2) || (D_80074BB0 == 0x12)) {
                    var_v1_2 += 7;
                }
                if ((D_80074BB0 == 0x13) || (D_80074BB0 == 3)) {
                    var_v1_2 = 0xA;
                }
                if ((D_80074BB0 == 1) || (D_80074BB0 == 0x11)) {
                    var_v1_2 = 6;
                }
                temp_v0 = sp18 + (var_v1_2 * 8);
                temp_a1 = (((Rec_func_802BCE2C_temp_v0 *) temp_v0)->m0);
                D_8005E9CC = temp_a1;
                D_80075F21 = (((Rec_func_802BCE2C_temp_v0 *) temp_v0)->m7);
                func_8022B588(&D_8007DC30);
                func_8022B090();
            }
        }
    }
    temp_fv1_3 = *(f32 *)0x21812C;
    if ((D_80045440 <= temp_fv1_3) || (var_s1 == temp_s2)) {
        temp_fv0f = *(f32 *)0x218130;
        if (M2C_FIELD(&D_80045438, f32 *, 4) == temp_fv0f) {
            M2C_FIELD(&D_80045438, f32 *, 4) = temp_fv1_3;
            D_80045440 = temp_fv0f;
            func_8023DF7C(&D_80075568, &D_80075518, 0, 0xA, 0, 2);
        }
    }
}
