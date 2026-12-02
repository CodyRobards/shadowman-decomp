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
extern float D_80075590;
extern float D_8007558C;
extern float D_80075594;
extern float D_8007559C;
extern int D_80052774;
/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */

f32 func_801132A0(f32);                             /* extern */
f32 func_80113BE0(f32);                             /* extern */
s32 func_80236A18(void *, f32 *, void *);  /* extern */
extern f32 D_80030C70;
extern char D_80052770[];
extern s32 D_80072C1C;
extern s32 D_80074E60;
extern s32 D_800751A8;
extern s32 D_80075558;
extern char D_80075568[];
extern char D_80075598[];

/* Warning: Gap in callee-saved word stack region.
 * Saved: [0x40, 0x44, 0x48, 0x4c, 0x58, 0x5c, 0x60, 0x64], gap at: 0x50. */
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
} Rec_func_80264180_temp_v0;
typedef struct {
    char pad0[0x24];
    f32 m24;
    f32 m28;
    f32 m2C;
} Rec_func_80264180_temp_v0_2;
typedef struct {
    char pad0[0x24];
    f32 m24;
    f32 m28;
    f32 m2C;
} Rec_func_80264180_temp_v0_3;
typedef struct {
    f32 m0;
    f32 m4;
    f32 m8;
    f32 mC;
    f32 m10;
    f32 m14;
    f32 m18;
    f32 m1C;
    s32 m20;
    f32 m24;
    f32 m28;
    s32 m2C;
} Rec_func_80264180_arg0;

void func_80264180(void *arg0) {
    f32 sp10;
    f32 sp14;
    f32 sp18;
    f32 sp20;
    f32 sp24;
    f32 sp28;
    f32 sp30[3];
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f1;
    f32 temp_f20;
    f32 temp_f20_2;
    f32 temp_f21;
    f32 temp_f21_2;
    f32 temp_f21_3;
    f32 temp_f22;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 temp_f7;
    f32 temp_f9;
    f32 var_a3;
    f32 var_f0;
    f32 var_f2;
    f32 var_f2_2;
    s32 *var_v0;
    
    s32 *var_v1;
    s32 var_v0_3;
    s32 var_v1_2;
    void *temp_v0;
    void *temp_v0_2;
    void *temp_v0_3;

    if (D_800751A8 == 1) {
s32 *var_v0_2;

        temp_f21_3 = (func_801132A0((f32) (D_80074E60 + 0x1E) * *(f32 *)0x20DDF4) * *(f32 *)0x20DDFC) + *(f32 *)0x20DE00;
        temp_f20_2 = *(f32 *)0x20DDF8;
        temp_f22 = func_80113BE0((f32) D_80074E60 * temp_f20_2) * *(f32 *)0x20DE04;
        var_f2_2 = D_80075590;
        sp10 = D_8007558C + (temp_f21_3 * func_80113BE0(temp_f22 * temp_f20_2));
        if (D_80074E60 < 0xC8) {
            var_f2_2 += (f32) (0x32 - ((s32) D_80074E60 / 4));
        }
        sp14 = var_f2_2;
        var_v1 = &D_80075558;
        var_f0 = temp_f21_3 * func_801132A0(temp_f22 * *(f32 *)0x20DE08);
        var_v0_2 = &D_80072C1C;
block_12:
        temp_v0_3 = (*var_v0_2 << 6) + *var_v1;
        sp18 = D_80075594 + var_f0;
        do { sp20 = (((Rec_func_80264180_temp_v0_3 *) temp_v0_3)->m24); } while (0);
        do { sp24 = (((Rec_func_80264180_temp_v0_3 *) temp_v0_3)->m28); } while (0);
        sp28 = (((Rec_func_80264180_temp_v0_3 *) temp_v0_3)->m2C);
        var_v0 = &D_80074E60;
    } else {
        if (D_800751A8 >= 2) {
            var_v0 = &D_80074E60;
            if (D_800751A8 != 2) {

            } else {
                temp_f21_2 = (f32) D_80074E60 * *(f32 *)0x20DE0C;
                temp_v0 = D_80075598 + 4;
                temp_f2 = temp_f21_2 + *(f32 *)0x20DE10;
                temp_f4 = *(f32 *)0x20DE14 - temp_f21_2;
                temp_f7 = (temp_f2 * D_8007559C) + (temp_f4 * (((Rec_func_80264180_temp_v0 *) temp_v0)->m4)) + (temp_f2 * (((Rec_func_80264180_temp_v0 *) temp_v0)->m8));
                sp30[2] = temp_f2;
                sp30[0] = temp_f2;
                sp30[1] = temp_f4;
                sp10 = temp_f7;
                M2C_FIELD(&sp10, f32 *, 4) = (f32) ((temp_f2 * (((Rec_func_80264180_temp_v0 *) temp_v0)->mC)) + (temp_f4 * (((Rec_func_80264180_temp_v0 *) temp_v0)->m10)) + (temp_f2 * (((Rec_func_80264180_temp_v0 *) temp_v0)->m14)));
                temp_v0_2 = temp_v0 - 0x34;
                M2C_FIELD(&sp10, f32 *, 8) = (f32) ((temp_f2 * (((Rec_func_80264180_temp_v0 *) temp_v0)->m18)) + (temp_f4 * (((Rec_func_80264180_temp_v0 *) temp_v0)->m1C)) + (temp_f2 * (((Rec_func_80264180_temp_v0 *) temp_v0)->m20)));
                temp_f0 = (((Rec_func_80264180_temp_v0_2 *) temp_v0_2)->m24);
                sp20 = temp_f0;
                temp_f1 = (((Rec_func_80264180_temp_v0_2 *) temp_v0_2)->m28);
                temp_f0_2 = (((Rec_func_80264180_temp_v0_2 *) temp_v0_2)->m2C);
                sp28 = temp_f0_2;
                sp10 = temp_f7 + temp_f0;
                sp14 += temp_f1;
                sp18 += temp_f0_2;
                sp24 = temp_f1 + *(f32 *)0x20DE18;
                var_v0 = &D_80074E60;
            }
        } else {
            var_v0 = (s32 *)0x80070000;
            if (D_800751A8 != 0) {

            } else {
s32 *var_v0_2;

                __repair_rows: { temp_f20 = *(f32 *)0x20DDE8; }
if (0) goto __repair_rows;
                temp_f21 = (func_801132A0((f32) (D_80074E60 + 0x1E) * *(f32 *)0x20DDE4) * *(f32 *)0x20DDEC) + *(f32 *)0x20DDF0;
                var_f2 = D_80075590;
                sp10 = D_8007558C + (temp_f21 * func_80113BE0((f32) (D_80074E60 + 0xB4) * temp_f20));
                if (D_80074E60 < 0x12C) {
                    var_f2 += (f32) (0x12C - D_80074E60);
                }
                sp14 = var_f2;
                var_v1 = (s32 *)0x80070000;
                var_f0 = temp_f21 * func_801132A0((f32) (D_80074E60 + 0xB4) * temp_f20);
                var_v0_2 = (s32 *)0x80070000;
                goto block_12;
            }
        }
    }
    var_a3 = sp10;
    (((Rec_func_80264180_arg0 *) arg0)->mC) = var_a3;
    (((Rec_func_80264180_arg0 *) arg0)->m10) = sp14;
    (((Rec_func_80264180_arg0 *) arg0)->m14) = sp18;
    var_v1_2 = 0;
    if (*var_v0 != 0) {
loop_18:
        var_v0_3 = D_80052774;
        if (var_v0_3 <= 0) {
            var_v0_3 = 1;
        }
        var_v1_2 += 1;
        if (var_v1_2 < var_v0_3) {
            temp_f4_2 = (((Rec_func_80264180_arg0 *) arg0)->m0);
            temp_f9 = (((Rec_func_80264180_arg0 *) arg0)->m4);
            temp_f2_2 = (((Rec_func_80264180_arg0 *) arg0)->m8);
            (((Rec_func_80264180_arg0 *) arg0)->m0) = (f32) (temp_f4_2 + (((((Rec_func_80264180_arg0 *) arg0)->mC) - temp_f4_2) / D_80030C70));
            (((Rec_func_80264180_arg0 *) arg0)->m4) = (f32) (temp_f9 + (((((Rec_func_80264180_arg0 *) arg0)->m10) - temp_f9) / D_80030C70));
            (((Rec_func_80264180_arg0 *) arg0)->m8) = (f32) (temp_f2_2 + (((((Rec_func_80264180_arg0 *) arg0)->m14) - temp_f2_2) / D_80030C70));
            goto loop_18;
        }
    } else {
        var_a3 = (((Rec_func_80264180_arg0 *) arg0)->mC);
        (((Rec_func_80264180_arg0 *) arg0)->m0) = var_a3;
        (((Rec_func_80264180_arg0 *) arg0)->m4) = (f32) (((Rec_func_80264180_arg0 *) arg0)->m10);
        (((Rec_func_80264180_arg0 *) arg0)->m8) = (f32) (((Rec_func_80264180_arg0 *) arg0)->m14);
    }
    func_80236A18(arg0, &sp20, arg0 + 0x18);
    (((Rec_func_80264180_arg0 *) arg0)->m18) = (f32) -(((Rec_func_80264180_arg0 *) arg0)->m18);
    (((Rec_func_80264180_arg0 *) arg0)->m1C) = (f32) -(((Rec_func_80264180_arg0 *) arg0)->m1C);
    (((Rec_func_80264180_arg0 *) arg0)->m24) = (f32) (((Rec_func_80264180_arg0 *) arg0)->m18);
    do {
        (((Rec_func_80264180_arg0 *) arg0)->m28) = (f32) (((Rec_func_80264180_arg0 *) arg0)->m1C);
        (((Rec_func_80264180_arg0 *) arg0)->m2C) = (s32) (((Rec_func_80264180_arg0 *) arg0)->m20);
        D_80074E60 += D_80052774;
    } while (0);
}
