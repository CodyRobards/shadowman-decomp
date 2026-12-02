/* machine draft (m2c) for sn-n64-281 -G8 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64 -fno-schedule-insns2, tried by autopilot */
f32 func_801132A0(f32);                             /* extern */
f32 func_80113BE0(f32);                             /* extern */
extern void *D_8005EA2C;

/* Warning: Gap in callee-saved word stack region.
 * Saved: [0x10, 0x14, 0x18, 0x28, 0x2c, 0x38, 0x3c, 0x40, 0x44], gap at: 0x1c. */
typedef struct {
    f32 m0;
    f32 m4;
    f32 m8;
} Rec_func_80239D9C_arg0;
typedef struct {
    f32 m0;
    f32 m4;
    f32 m8;
    f32 mC;
    f32 m10;
    f32 m14;
    f32 m18;
    f32 m1C;
    f32 m20;
} Rec_func_80239D9C_arg1;
typedef struct {
    char pad0[0xDC];
    f32 mDC;
    char padE0[0x18];
    f32 mF8;
} Rec_func_80239D9C_D_8005EA2C;

void func_80239D9C(void *arg0, void *arg1) {
    f32 temp_fs0;
    f32 temp_fs0_2;
    f32 temp_fs0_3;
    f32 temp_fs0_4;
    f32 temp_fs0f;
    f32 temp_fs0f_2;
    f32 temp_fs1;
    f32 temp_fs1f;
    f32 temp_fs2;
    f32 temp_fs2_2;
    f32 temp_ft0;
    f32 temp_ft0f;
    f32 temp_ft2;
    f32 temp_fv0;
    f32 temp_fv0_2;
    f32 temp_fv1;
    f32 temp_fv1_2;
    f32 temp_fv1f;
    f32 temp_fv1f_2;
    f32 temp;

    do { do { temp_fs0 = *(f32 *)0x2024A8;
    temp_fs1f = func_80113BE0((((Rec_func_80239D9C_arg0 *) arg0)->m0) * temp_fs0);
    temp_fs2 = func_801132A0((((Rec_func_80239D9C_arg0 *) arg0)->m0) * temp_fs0);
    temp_fs1 = func_80113BE0((((Rec_func_80239D9C_arg0 *) arg0)->m4) * temp_fs0);
    temp_fs0f = func_801132A0((((Rec_func_80239D9C_arg0 *) arg0)->m4) * temp_fs0);
    do { temp_fs0_2 = func_80113BE0((((Rec_func_80239D9C_arg0 *) arg0)->m8) * temp_fs0);
    temp_fv0 = func_801132A0((((Rec_func_80239D9C_arg0 *) arg0)->m8) * temp_fs0);
    temp_fv1f = -temp_fs2;
    temp_fv1f_2 = temp_fv1f * temp_fs1;
    temp_fs2_2 = temp_fs2 * temp_fs0f;
    temp_ft2 = temp_fs2 * temp_fv0;
    do { do { temp_ft0 = temp_fs0f * temp_fv0; } while (0); } while (0);
    temp = temp_ft0 * temp_fs1f;
    temp_fs0f_2 = temp_fs0_2 * temp_fs0f; } while (0);
    temp_fv0_2 = temp_fv0 * temp_fs1;
    do {
        temp_fv1 = temp_fv0_2 * temp_fs1f;
        temp_fs0_3 = temp_fs0_2 * temp_fs1;
        temp_ft0f = temp;
        (((Rec_func_80239D9C_arg1 *) arg1)->m1C) = temp_fs1f;
        (((Rec_func_80239D9C_arg1 *) arg1)->m4) = (f32) (temp_fv1f * temp_fs0_2);
        (((Rec_func_80239D9C_arg1 *) arg1)->m10) = temp_ft2;
        (((Rec_func_80239D9C_arg1 *) arg1)->m18) = temp_fv1f_2;
        (((Rec_func_80239D9C_arg1 *) arg1)->m20) = temp_fs2_2;
        temp_fv1_2 = temp_fv1 + temp_fs0f_2;
        (((Rec_func_80239D9C_arg1 *) arg1)->m0) = (f32) (temp_ft0 - (temp_fs0_3 * temp_fs1f));
        temp_fs0_4 = temp_fs0_3 - temp_ft0f;
        (((Rec_func_80239D9C_arg1 *) arg1)->m8) = (f32) ((temp_fs0f_2 * temp_fs1f) + temp_fv0_2);
        (((Rec_func_80239D9C_arg1 *) arg1)->mC) = temp_fv1_2;
        (((Rec_func_80239D9C_arg1 *) arg1)->m14) = temp_fs0_4;
        (((Rec_func_80239D9C_arg1 *) arg1)->m18) = (f32) (temp_fv1f_2 / (((Rec_func_80239D9C_D_8005EA2C *) D_8005EA2C)->mF8));
        (((Rec_func_80239D9C_arg1 *) arg1)->m1C) = (f32) (temp_fs1f / (((Rec_func_80239D9C_D_8005EA2C *) D_8005EA2C)->mF8));
        (((Rec_func_80239D9C_arg1 *) arg1)->m20) = (f32) (temp_fs2_2 / (((Rec_func_80239D9C_D_8005EA2C *) D_8005EA2C)->mF8));
        (((Rec_func_80239D9C_arg1 *) arg1)->mC) = (f32) (temp_fv1_2 * (((Rec_func_80239D9C_D_8005EA2C *) D_8005EA2C)->mDC));
        (((Rec_func_80239D9C_arg1 *) arg1)->m10) = (f32) (temp_ft2 * (((Rec_func_80239D9C_D_8005EA2C *) D_8005EA2C)->mDC));
        (((Rec_func_80239D9C_arg1 *) arg1)->m14) = (f32) (temp_fs0_4 * (((Rec_func_80239D9C_D_8005EA2C *) D_8005EA2C)->mDC));
    } while (0); } while (0); } while (0);
}
