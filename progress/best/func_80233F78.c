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

M2C_UNK func_80234780();                            /* extern */
M2C_UNK func_80239AEC(void *, void *);              /* extern */
M2C_UNK func_80239D9C(void *, void *);              /* extern */
extern void *D_8005EA2C;

typedef struct {
    f32 m0;
    f32 m4;
    f32 m8;
    char padC[0x30];
    f32 m3C;
    f32 m40;
    f32 m44;
    f32 m48;
    f32 m4C;
    f32 m50;
    f32 m54;
    f32 m58;
    f32 m5C;
    f32 m60;
    f32 m64;
    f32 m68;
    f32 m6C;
    char pad70[0x20];
    f32 m90;
    f32 m94;
    f32 m98;
    f32 m9C;
    f32 mA0;
    f32 mA4;
    f32 mA8;
    f32 mAC;
    f32 mB0;
    f32 mB4;
    f32 mB8;
    f32 mBC;
    f32 mC0;
    f32 mC4;
    f32 mC8;
    f32 mCC;
    f32 mD0;
    f32 mD4;
    char padD8[0x4];
    f32 mDC;
    char padE0[0x1C];
    f32 mFC;
    f32 m100;
    f32 m104;
} Rec_func_80233F78_arg0;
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
} Rec_func_80233F78_temp_s1;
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
} Rec_func_80233F78_temp_s2_2;

void func_80233F78(void *arg0) {
    f32 sp10[3];
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f0_4;
    f32 temp_f11;
    f32 temp_f13;
    f32 temp_f13_2;
    f32 temp_f2;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 temp_f6;
    f32 temp_f6_2;
    void *temp_s1;
    void *temp_s2;
    void *temp_s2_2;

    do { do { do { do { temp_f11 = (((Rec_func_80233F78_arg0 *) arg0)->mFC) * (temp_f2 = *(f32 *)0x2022F4); } while (0); } while (0); } while (0); } while (0);
    temp_s2 = arg0 + 0x18;
    temp_s1 = arg0 + 0x3C;
    temp_f0 = (((Rec_func_80233F78_arg0 *) arg0)->m100) * temp_f2;
    D_8005EA2C = arg0;
    (((Rec_func_80233F78_arg0 *) arg0)->mCC) = temp_f11;
    (((Rec_func_80233F78_arg0 *) arg0)->mD0) = temp_f0;
    (((Rec_func_80233F78_arg0 *) arg0)->mD4) = (f32) -temp_f0;
    temp_f0_2 = temp_f11 / (((Rec_func_80233F78_arg0 *) arg0)->mD0);
    (((Rec_func_80233F78_arg0 *) arg0)->mDC) = temp_f0_2;
    (((Rec_func_80233F78_arg0 *) arg0)->m104) = (f32) (*(f32 *)0x2022F8 / temp_f0_2);
    func_80239D9C(temp_s2, temp_s1);
    temp_s2_2 = arg0 + 0x6C;
    func_80239AEC(temp_s2, temp_s2_2);
    temp_f3 = (((Rec_func_80233F78_arg0 *) arg0)->m0);
    temp_f6 = (((Rec_func_80233F78_arg0 *) arg0)->m4);
    temp_f13 = (((Rec_func_80233F78_arg0 *) arg0)->m8);
    M2C_FIELD(sp10, f32 *, 4) = (f32) ((temp_f3 * (((Rec_func_80233F78_temp_s1 *) temp_s1)->mC)) + (temp_f6 * (((Rec_func_80233F78_temp_s1 *) temp_s1)->m10)) + (temp_f13 * (((Rec_func_80233F78_temp_s1 *) temp_s1)->m14)));
    temp_f4 = (temp_f3 * (((Rec_func_80233F78_arg0 *) arg0)->m3C)) + (temp_f6 * (((Rec_func_80233F78_temp_s1 *) temp_s1)->m4)) + (temp_f13 * (((Rec_func_80233F78_temp_s1 *) temp_s1)->m8));
    M2C_FIELD(sp10, f32 *, 8) = (f32) ((temp_f3 * (((Rec_func_80233F78_temp_s1 *) temp_s1)->m18)) + (temp_f6 * (((Rec_func_80233F78_temp_s1 *) temp_s1)->m1C)) + (temp_f13 * (((Rec_func_80233F78_temp_s1 *) temp_s1)->m20)));
    (((Rec_func_80233F78_arg0 *) arg0)->m60) = (f32) -temp_f4;
    sp10[0] = temp_f4;
    temp_f3_2 = (((Rec_func_80233F78_arg0 *) arg0)->m0);
    (((Rec_func_80233F78_arg0 *) arg0)->m64) = (f32) -sp10[1];
    temp_f6_2 = (((Rec_func_80233F78_arg0 *) arg0)->m4);
    (((Rec_func_80233F78_arg0 *) arg0)->m68) = (f32) -sp10[2];
    temp_f13_2 = (((Rec_func_80233F78_arg0 *) arg0)->m8);
    M2C_FIELD(sp10, f32 *, 4) = (f32) ((temp_f3_2 * (((Rec_func_80233F78_temp_s2_2 *) temp_s2_2)->mC)) + (temp_f6_2 * (((Rec_func_80233F78_temp_s2_2 *) temp_s2_2)->m10)) + (temp_f13_2 * (((Rec_func_80233F78_temp_s2_2 *) temp_s2_2)->m14)));
    temp_f4_2 = (temp_f3_2 * (((Rec_func_80233F78_arg0 *) arg0)->m6C)) + (temp_f6_2 * (((Rec_func_80233F78_temp_s2_2 *) temp_s2_2)->m4)) + (temp_f13_2 * (((Rec_func_80233F78_temp_s2_2 *) temp_s2_2)->m8));
    sp10[0] = temp_f4_2;
    M2C_FIELD(sp10, f32 *, 8) = (f32) ((temp_f3_2 * (((Rec_func_80233F78_temp_s2_2 *) temp_s2_2)->m18)) + (temp_f6_2 * (((Rec_func_80233F78_temp_s2_2 *) temp_s2_2)->m1C)) + (temp_f13_2 * (((Rec_func_80233F78_temp_s2_2 *) temp_s2_2)->m20)));
    temp_f0_3 = (((Rec_func_80233F78_arg0 *) arg0)->mCC);
    (((Rec_func_80233F78_arg0 *) arg0)->m90) = (f32) -temp_f4_2;
    (((Rec_func_80233F78_arg0 *) arg0)->m94) = (f32) -sp10[1];
    temp_f0_4 = (((Rec_func_80233F78_arg0 *) arg0)->mD4);
    (((Rec_func_80233F78_arg0 *) arg0)->mB4) = (f32) (((Rec_func_80233F78_arg0 *) arg0)->m54);
    (((Rec_func_80233F78_arg0 *) arg0)->mB8) = (f32) (((Rec_func_80233F78_arg0 *) arg0)->m58);
    (((Rec_func_80233F78_arg0 *) arg0)->m98) = (f32) -sp10[2];
    (((Rec_func_80233F78_arg0 *) arg0)->m9C) = (f32) ((((Rec_func_80233F78_arg0 *) arg0)->m3C) * temp_f0_3);
    (((Rec_func_80233F78_arg0 *) arg0)->mA0) = (f32) ((((Rec_func_80233F78_arg0 *) arg0)->m40) * temp_f0_3);
    (((Rec_func_80233F78_arg0 *) arg0)->mA4) = (f32) ((((Rec_func_80233F78_arg0 *) arg0)->m44) * temp_f0_3);
    (((Rec_func_80233F78_arg0 *) arg0)->mC0) = (f32) ((((Rec_func_80233F78_arg0 *) arg0)->m60) * (((Rec_func_80233F78_arg0 *) arg0)->mCC));
    (((Rec_func_80233F78_arg0 *) arg0)->mA8) = (f32) ((((Rec_func_80233F78_arg0 *) arg0)->m48) * temp_f0_4);
    (((Rec_func_80233F78_arg0 *) arg0)->mAC) = (f32) ((((Rec_func_80233F78_arg0 *) arg0)->m4C) * temp_f0_4);
    (((Rec_func_80233F78_arg0 *) arg0)->mB0) = (f32) ((((Rec_func_80233F78_arg0 *) arg0)->m50) * temp_f0_4);
    (((Rec_func_80233F78_arg0 *) arg0)->mC4) = (f32) ((((Rec_func_80233F78_arg0 *) arg0)->m64) * (((Rec_func_80233F78_arg0 *) arg0)->mD4));
    {
        (((Rec_func_80233F78_arg0 *) arg0)->mBC) = (f32) (((Rec_func_80233F78_arg0 *) arg0)->m5C);
        (((Rec_func_80233F78_arg0 *) arg0)->mC8) = (f32) (((Rec_func_80233F78_arg0 *) arg0)->m68);
        func_80234780();
    }
}
