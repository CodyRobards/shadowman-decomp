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

void *func_8021E37C(s32);                           /* extern */
M2C_UNK func_80222D10(void *, u32, M2C_UNK, M2C_UNK *, void *); /* extern */
M2C_UNK func_8025DD7C(M2C_UNK *, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
s32 func_80296738(s32);                             /* extern */
s32 func_802968C0(M2C_UNK, M2C_UNK);                /* extern */
M2C_UNK func_802A5D00(void *, M2C_UNK *);           /* extern */
f32 func_802A65D0(void *, M2C_UNK, M2C_UNK);        /* extern */
extern M2C_UNK *D_8002C1B0;
extern s32 D_8002C804;
extern M2C_UNK D_80036B9C;
extern void *D_8005EA2C;

typedef struct { unsigned int field_0; int field_4; } __repair_record_temp_s0_2;
typedef struct {
    char pad0[0xC];
    void *mC;
    char pad10[0x1C];
    f32 m2C;
    f32 m30;
    char pad34[0x20];
    f32 m54;
    f32 m58;
    f32 m5C;
    f32 m60;
} Rec_func_802B1F74_arg0;
typedef struct {
    char pad0[0x8];
    f32 m8;
    f32 mC;
    f32 m10;
} Rec_func_802B1F74_temp_v1;
typedef struct {
    s16 m0;
    s16 m2;
    s16 m4;
    char pad6[0xA];
    s16 m10;
    char pad12[0xE];
    s16 m20;
    char pad22[0xE];
    s16 m30;
} Rec_func_802B1F74_var_a2;
typedef struct {
    f32 m0;
    f32 m4;
    f32 m8;
} Rec_func_802B1F74_D_8005EA2C;
typedef struct {
    char pad0[0x2];
    s16 m2;
    s16 m4;
} Rec_func_802B1F74_temp_v1_2;
typedef struct {
    char pad0[0x8];
    f32 m8;
    f32 mC;
    f32 m10;
} Rec_func_802B1F74_var_a3;
typedef struct {
    char pad0[0x2];
    s16 m2;
    s16 m4;
} Rec_func_802B1F74_temp_v1_3;
typedef struct {
    char pad0[0x2];
    s16 m2;
    s16 m4;
} Rec_func_802B1F74_temp_v1_4;
typedef struct {
    char pad0[0x6];
    s16 m6;
    s16 m8;
    s16 mA;
    s8 mC;
    s8 mD;
    s8 mE;
    s8 mF;
} Rec_func_802B1F74_temp_v0_2;
typedef struct {
    char pad0[0x34];
    u8 m34;
    u8 m35;
} Rec_func_802B1F74_D_8002C1B0;
typedef struct {
    char pad0[0x6];
    s16 m6;
    s16 m8;
    s16 mA;
    s8 mC;
    s8 mD;
    s8 mE;
    s8 mF;
} Rec_func_802B1F74_temp_t0;
typedef struct {
    char pad0[0x6];
    s16 m6;
    s16 m8;
    s16 mA;
    s8 mC;
    s8 mD;
    s8 mE;
    s8 mF;
} Rec_func_802B1F74_var_a2_2;
typedef struct {
    char pad0[0x6];
    s16 m6;
    s16 m8;
    s16 mA;
    s8 mC;
    s8 mD;
    s8 mE;
    s8 mF;
} Rec_func_802B1F74_temp_v1_5;
typedef struct {
    char pad0[0x6];
    s16 m6;
    s16 m8;
    s16 mA;
    s8 mC;
    s8 mD;
    s8 mE;
    s8 mF;
} Rec_func_802B1F74_temp_v1_6;
typedef struct {
    char pad0[0x6];
    s16 m6;
    s16 m8;
    s16 mA;
    s8 mC;
    s8 mD;
    s8 mE;
    s8 mF;
} Rec_func_802B1F74_var_v1_2;

void func_802B1F74(void *arg0) {
    f32 sp18[3];
    f32 sp28[3];
    M2C_UNK sp38;
    f32 sp50[7];
    M2C_UNK sp6C;
    s32 sp9C[3];
    s8 spA8;
    s32 spB8;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f0_4;
    f32 temp_f0_5;
    f32 temp_f2;
    f32 temp_f3;
    f32 temp_f4;
    f32 temp_f9;
    f32 temp_f9_2;
    f32 temp_f9_3;
    f32 temp_f9_4;
    f32 temp_f9_5;
    f32 temp_f9_6;
    f32 var_f0;
    f32 var_f3;
    s32 temp_s0;
    s32 temp_v0;
    s32 var_a0;
    s32 var_a3_2;
    s32 var_t0;
    s32 var_t2;
    s32 var_t4;
    s32 var_v1;
    u32 temp_t6;
    u32 temp_t7;
    u32 temp_v0_3;
    u32 var_a1;
    u32 var_t1;
    u32 var_t1_2;
    void *temp_s0_2;
    void *temp_t0;
    void *temp_v0_2;
    void *temp_v1;
    void *temp_v1_2;
    void *temp_v1_3;
    void *temp_v1_4;
    void *temp_v1_5;
    void *temp_v1_6;
    void *var_a2;
    void *var_a2_2;
    void *var_a3;
    void *var_v1_2;
  s32 __repair_narrow_var_t2;

    temp_s0 = (s32) (((Rec_func_802B1F74_arg0 *) arg0)->m60) * 0x10;
    temp_v0 = func_80296738(D_8002C804) + temp_s0;
    spB8 = temp_v0;
    if (temp_v0 != 0) {
        sp50[3] = (((Rec_func_802B1F74_arg0 *) arg0)->m54);
        sp50[4] = (((Rec_func_802B1F74_arg0 *) arg0)->m58);
        sp50[5] = (((Rec_func_802B1F74_arg0 *) arg0)->m5C);
        sp9C[0] = func_802968C0(0x1C, 0);
        sp50[2] = 0.0f;
        sp50[0] = 0.0f;
        sp9C[2] = 0;
        sp9C[1] = 0;
        spA8 = 0xFF;
        sp50[1] = *(f32 *)0x2169B0;
        sp50[6] = func_802A65D0(arg0, 0x3F800000, 0x3F733333);
        func_802A5D00(arg0 + 0x6C, &sp6C);
        func_8025DD7C(&sp38, 2, 0x46, -1);
    }
    temp_s0_2 = (((Rec_func_802B1F74_arg0 *) arg0)->mC);
    if ((temp_s0_2 != NULL) && ((u32) ((__repair_record_temp_s0_2*)temp_s0_2)->field_0 >= 2U)) {
        D_8002C1B0 = &D_80036B9C;
        temp_v0_2 = func_8021E37C((((__repair_record_temp_s0_2*)temp_s0_2)->field_0 - 1) * 4);
        var_t1 = 0;
        if (temp_v0_2 != NULL) {
            var_t0 = ((__repair_record_temp_s0_2*)temp_s0_2)->field_4;
            temp_v1 = temp_s0_2 + (var_t0 * 0xC);
            temp_f0 = (((Rec_func_802B1F74_temp_v1 *) temp_v1)->m8) - (((Rec_func_802B1F74_arg0 *) arg0)->m54);
            sp28[0] = temp_f0;
            sp18[0] = temp_f0;
            temp_f9 = (((Rec_func_802B1F74_temp_v1 *) temp_v1)->mC) - (((Rec_func_802B1F74_arg0 *) arg0)->m58);
            temp_f4 = *(f32 *)0x2169B4;
            sp28[1] = temp_f9;
            sp18[1] = temp_f9;
            temp_f0_2 = (((Rec_func_802B1F74_temp_v1 *) temp_v1)->m10) - (((Rec_func_802B1F74_arg0 *) arg0)->m5C);
            sp18[1] = temp_f9 + temp_f4;
            sp28[1] = temp_f9 - temp_f4;
            sp28[2] = temp_f0_2;
            sp18[2] = temp_f0_2;
            var_a1 = 0;
            if ((((__repair_record_temp_s0_2*)temp_s0_2)->field_0 - 1) != 0) {
                var_a2 = temp_v0_2;
                var_a3 = temp_v1;
                do {
                    (((Rec_func_802B1F74_var_a2 *) var_a2)->m0) = (s16) (s32) (sp18[0] - (((Rec_func_802B1F74_D_8005EA2C *) D_8005EA2C)->m0));
                    (((Rec_func_802B1F74_var_a2 *) var_a2)->m2) = (s16) (s32) (sp18[1] - (((Rec_func_802B1F74_D_8005EA2C *) D_8005EA2C)->m4));
                    (((Rec_func_802B1F74_var_a2 *) var_a2)->m4) = (s16) (s32) (sp18[2] - (((Rec_func_802B1F74_D_8005EA2C *) D_8005EA2C)->m8));
                    (((Rec_func_802B1F74_var_a2 *) var_a2)->m10) = (s16) (s32) (sp28[0] - (((Rec_func_802B1F74_D_8005EA2C *) D_8005EA2C)->m0));
                    temp_v1_2 = var_a2 + 0x10;
                    (((Rec_func_802B1F74_temp_v1_2 *) temp_v1_2)->m2) = (s16) (s32) (sp28[1] - (((Rec_func_802B1F74_D_8005EA2C *) D_8005EA2C)->m4));
                    var_a3 += 0xC;
                    var_t0 += 1;
                    (((Rec_func_802B1F74_temp_v1_2 *) temp_v1_2)->m4) = (s16) (s32) (sp28[2] - (((Rec_func_802B1F74_D_8005EA2C *) D_8005EA2C)->m8));
                    if (var_t0 == 0xC) {
                        var_a3 = temp_s0_2;
                        var_t0 = 0;
                    }
                    temp_f3 = (((Rec_func_802B1F74_var_a3 *) var_a3)->m8) - (((Rec_func_802B1F74_arg0 *) arg0)->m54);
                    sp28[0] = temp_f3;
                    sp18[0] = temp_f3;
                    temp_f9_2 = (((Rec_func_802B1F74_var_a3 *) var_a3)->mC) - (((Rec_func_802B1F74_arg0 *) arg0)->m58);
                    sp28[1] = temp_f9_2;
                    sp18[1] = temp_f9_2;
                    temp_f9_3 = temp_f9_2 - temp_f4;
                    temp_f2 = (((Rec_func_802B1F74_var_a3 *) var_a3)->m10) - (((Rec_func_802B1F74_arg0 *) arg0)->m5C);
                    sp18[1] = temp_f9_2 + temp_f4;
                    sp28[1] = temp_f9_3;
                    sp28[2] = temp_f2;
                    sp18[2] = temp_f2;
                    (((Rec_func_802B1F74_var_a2 *) var_a2)->m20) = (s16) (s32) (temp_f3 - (((Rec_func_802B1F74_D_8005EA2C *) D_8005EA2C)->m0));
                    temp_v1_3 = var_a2 + 0x20;
                    (((Rec_func_802B1F74_temp_v1_3 *) temp_v1_3)->m2) = (s16) (s32) (temp_f9_3 - (((Rec_func_802B1F74_D_8005EA2C *) D_8005EA2C)->m4));
                    (((Rec_func_802B1F74_temp_v1_3 *) temp_v1_3)->m4) = (s16) (s32) (sp28[2] - (((Rec_func_802B1F74_D_8005EA2C *) D_8005EA2C)->m8));
                    (((Rec_func_802B1F74_var_a2 *) var_a2)->m30) = (s16) (s32) (sp18[0] - (((Rec_func_802B1F74_D_8005EA2C *) D_8005EA2C)->m0));
                    temp_v1_4 = var_a2 + 0x30;
                    (((Rec_func_802B1F74_temp_v1_4 *) temp_v1_4)->m2) = (s16) (s32) (sp18[1] - (((Rec_func_802B1F74_D_8005EA2C *) D_8005EA2C)->m4));
                    var_t1 += 1;
                    var_a1 += 4;
                    (((Rec_func_802B1F74_temp_v1_4 *) temp_v1_4)->m4) = (s16) (s32) (sp18[2] - (((Rec_func_802B1F74_D_8005EA2C *) D_8005EA2C)->m8));
                    var_a2 += 0x40;
                } while (var_t1 < (u32) (((__repair_record_temp_s0_2*)temp_s0_2)->field_0 - 1));
            }
            temp_f0_3 = ((((Rec_func_802B1F74_arg0 *) arg0)->m30) / (((Rec_func_802B1F74_arg0 *) arg0)->m2C)) * *(f32 *)0x2169B8;
            var_f3 = 0.0f;
            temp_f9_4 = *(f32 *)0x2169BC;
            if (temp_f9_4 > temp_f0_3) {
                var_a0 = (s32) temp_f0_3;
            } else {
                var_a0 = (s32) (temp_f0_3 - temp_f9_4) | 0x80000000;
            }
            temp_f0_4 = ((((Rec_func_802B1F74_arg0 *) arg0)->m30) / (((Rec_func_802B1F74_arg0 *) arg0)->m2C)) * *(f32 *)0x2169C4;
            temp_f9_5 = *(f32 *)0x2169C8;
            var_t4 = var_a0;
            if (!(temp_f9_5 <= temp_f0_4)) {
                var_v1 = (s32) temp_f0_4;
            } else {
                var_v1 = (s32) (temp_f0_4 - temp_f9_5) | 0x80000000;
            }
            temp_f0_5 = ((((Rec_func_802B1F74_arg0 *) arg0)->m30) / (((Rec_func_802B1F74_arg0 *) arg0)->m2C)) * *(f32 *)0x2169CC;
            temp_f9_6 = *(f32 *)0x2169D0;
            var_t2 = var_v1;
            if (!(temp_f9_6 <= temp_f0_5)) {
                var_a3_2 = (s32) temp_f0_5;
            } else {
                var_a3_2 = (s32) (temp_f0_5 - temp_f9_6) | 0x80000000;
            }
            temp_v0_3 = ((__repair_record_temp_s0_2*)temp_s0_2)->field_0 - 1;
            var_t1_2 = 0;
            temp_t7 = (u32) (var_t4 & 0xFF) / temp_v0_3;
            temp_t6 = (u32) (var_t2 & 0xFF) / temp_v0_3;
            if (var_a1 != 0) {
                temp_t0 = temp_v0_2 + 0x10;
                var_a2_2 = temp_v0_2;
                do {
                    temp_v1_5 = var_a2_2 + 0x10;
                    if (var_t1_2 == 0) {
                        (((Rec_func_802B1F74_temp_v0_2 *) temp_v0_2)->m6) = 0;
                        (((Rec_func_802B1F74_temp_v0_2 *) temp_v0_2)->m8) = 0;
                        (((Rec_func_802B1F74_temp_v0_2 *) temp_v0_2)->mC) = 0;
                        (((Rec_func_802B1F74_temp_v0_2 *) temp_v0_2)->mD) = 0;
                        (((Rec_func_802B1F74_temp_v0_2 *) temp_v0_2)->mE) = 0;
                        (((Rec_func_802B1F74_temp_v0_2 *) temp_v0_2)->mF) = (s8) var_a3_2;
                        (((Rec_func_802B1F74_temp_v0_2 *) temp_v0_2)->mA) = (s16) ((s32) (var_f3 * (f32) (((Rec_func_802B1F74_D_8002C1B0 *) D_8002C1B0)->m35)) << 6);
                        (((Rec_func_802B1F74_temp_t0 *) temp_t0)->m6) = 0;
                        (((Rec_func_802B1F74_temp_t0 *) temp_t0)->m8) = (s16) ((((Rec_func_802B1F74_D_8002C1B0 *) D_8002C1B0)->m34) << 6);
                        (((Rec_func_802B1F74_temp_t0 *) temp_t0)->mC) = 0;
                        (((Rec_func_802B1F74_temp_t0 *) temp_t0)->mD) = 0;
                        (((Rec_func_802B1F74_temp_t0 *) temp_t0)->mE) = 0;
                        (((Rec_func_802B1F74_temp_t0 *) temp_t0)->mF) = (s8) var_a3_2;
                        (((Rec_func_802B1F74_temp_t0 *) temp_t0)->mA) = (s16) ((s32) (var_f3 * (f32) (((Rec_func_802B1F74_D_8002C1B0 *) D_8002C1B0)->m35)) << 6);
                    } else {
                        (((Rec_func_802B1F74_var_a2_2 *) var_a2_2)->m6) = 0;
                        (((Rec_func_802B1F74_var_a2_2 *) var_a2_2)->m8) = 0;
                        (((Rec_func_802B1F74_var_a2_2 *) var_a2_2)->mC) = 0;
                        (((Rec_func_802B1F74_var_a2_2 *) var_a2_2)->mD) = (s8) var_t4;
                        (((Rec_func_802B1F74_var_a2_2 *) var_a2_2)->mE) = (s8) var_t2;
                        (((Rec_func_802B1F74_var_a2_2 *) var_a2_2)->mF) = (s8) var_a3_2;
                        (((Rec_func_802B1F74_var_a2_2 *) var_a2_2)->mA) = (s16) ((s32) (var_f3 * (f32) (((Rec_func_802B1F74_D_8002C1B0 *) D_8002C1B0)->m35)) << 6);
                        (((Rec_func_802B1F74_temp_v1_5 *) temp_v1_5)->m6) = 0;
                        (((Rec_func_802B1F74_temp_v1_5 *) temp_v1_5)->m8) = (s16) ((((Rec_func_802B1F74_D_8002C1B0 *) D_8002C1B0)->m34) << 6);
                        (((Rec_func_802B1F74_temp_v1_5 *) temp_v1_5)->mC) = 0;
                        (((Rec_func_802B1F74_temp_v1_5 *) temp_v1_5)->mD) = (s8) var_t4;
                        (((Rec_func_802B1F74_temp_v1_5 *) temp_v1_5)->mE) = (s8) var_t2;
                        (((Rec_func_802B1F74_temp_v1_5 *) temp_v1_5)->mF) = (s8) var_a3_2;
                        (((Rec_func_802B1F74_temp_v1_5 *) temp_v1_5)->mA) = (s16) ((s32) (var_f3 * (f32) (((Rec_func_802B1F74_D_8002C1B0 *) D_8002C1B0)->m35)) << 6);
                    }
                    temp_v1_6 = var_a2_2 + 0x20;
                    if (var_t1_2 == (((__repair_record_temp_s0_2*)temp_s0_2)->field_0 - 2)) {
                        (((Rec_func_802B1F74_temp_v1_6 *) temp_v1_6)->m6) = 0;
                        (((Rec_func_802B1F74_temp_v1_6 *) temp_v1_6)->m8) = (s16) ((((Rec_func_802B1F74_D_8002C1B0 *) D_8002C1B0)->m34) << 6);
                        (((Rec_func_802B1F74_temp_v1_6 *) temp_v1_6)->mC) = 0;
                        (((Rec_func_802B1F74_temp_v1_6 *) temp_v1_6)->mD) = 0;
                        (((Rec_func_802B1F74_temp_v1_6 *) temp_v1_6)->mE) = 0;
                        (((Rec_func_802B1F74_temp_v1_6 *) temp_v1_6)->mF) = (s8) var_a3_2;
                        (((Rec_func_802B1F74_temp_v1_6 *) temp_v1_6)->mA) = (s16) ((s32) (var_f3 * (f32) (((Rec_func_802B1F74_D_8002C1B0 *) D_8002C1B0)->m35)) << 6);
                        var_v1_2 = var_a2_2 + 0x30;
                        (((Rec_func_802B1F74_var_v1_2 *) var_v1_2)->m6) = 0;
                        (((Rec_func_802B1F74_var_v1_2 *) var_v1_2)->m8) = 0;
                        var_f0 = var_f3 * (f32) (((Rec_func_802B1F74_D_8002C1B0 *) D_8002C1B0)->m35);
                        (((Rec_func_802B1F74_var_v1_2 *) var_v1_2)->mC) = 0;
                        (((Rec_func_802B1F74_var_v1_2 *) var_v1_2)->mD) = 0;
                        (((Rec_func_802B1F74_var_v1_2 *) var_v1_2)->mE) = 0;
                    } else {
                        (((Rec_func_802B1F74_temp_v1_6 *) temp_v1_6)->m6) = 0;
                        (((Rec_func_802B1F74_temp_v1_6 *) temp_v1_6)->m8) = (s16) ((((Rec_func_802B1F74_D_8002C1B0 *) D_8002C1B0)->m34) << 6);
                        (((Rec_func_802B1F74_temp_v1_6 *) temp_v1_6)->mC) = 0;
                        (((Rec_func_802B1F74_temp_v1_6 *) temp_v1_6)->mD) = (s8) var_t4;
                        __repair_narrow_var_t2 = (s8) var_t2;
                        (((Rec_func_802B1F74_temp_v1_6 *) temp_v1_6)->mE) = __repair_narrow_var_t2;
                        (((Rec_func_802B1F74_temp_v1_6 *) temp_v1_6)->mF) = (s8) var_a3_2;
                        (((Rec_func_802B1F74_temp_v1_6 *) temp_v1_6)->mA) = (s16) ((s32) (var_f3 * (f32) (((Rec_func_802B1F74_D_8002C1B0 *) D_8002C1B0)->m35)) << 6);
                        var_v1_2 = var_a2_2 + 0x30;
                        (((Rec_func_802B1F74_var_v1_2 *) var_v1_2)->m6) = 0;
                        (((Rec_func_802B1F74_var_v1_2 *) var_v1_2)->m8) = 0;
                        var_f0 = var_f3 * (f32) (((Rec_func_802B1F74_D_8002C1B0 *) D_8002C1B0)->m35);
                        (((Rec_func_802B1F74_var_v1_2 *) var_v1_2)->mC) = 0;
                        (((Rec_func_802B1F74_var_v1_2 *) var_v1_2)->mD) = (s8) var_t4;
                        (((Rec_func_802B1F74_var_v1_2 *) var_v1_2)->mE) = __repair_narrow_var_t2;
                    }
                    (((Rec_func_802B1F74_var_v1_2 *) var_v1_2)->mF) = (s8) var_a3_2;
                    (((Rec_func_802B1F74_var_v1_2 *) var_v1_2)->mA) = (s16) ((s32) var_f0 << 6);
                    var_t4 -= temp_t7;
                    var_t2 -= temp_t6;
                    var_a2_2 += 0x40;
                    var_t1_2 += 4;
                    var_f3 += *(f32 *)0x2169C0;
                } while (var_t1_2 < var_a1);
            }
            func_80222D10(temp_v0_2, var_a1, 4, D_8002C1B0, arg0 + 0x54);
        }
    }
}
