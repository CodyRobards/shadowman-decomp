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

void alSndpSetPitch(void *, f32); /* matched callee */
s32 func_80104A14(s32); /* matched callee */
void func_80104BC0(s32 *, s32); /* matched callee */
void func_80106848(u32, s32); /* matched callee */
s32 func_80106874(s32); /* matched callee */
s32 func_8010F020(void *, void *); /* matched callee */
void func_8010F0E0(void *, s16); /* matched callee */
s32 func_8010F130(void *); /* matched callee */
void func_8010FD60(void *, s16); /* matched callee */
s32 func_8011B460(s32 *, u32, s32 *); /* matched callee */
s32 func_8011B5BC(void); /* matched callee */
void func_8011B5CC(void); /* matched callee */
M2C_UNK alSndpPlay(M2C_UNK *);                      /* extern */
M2C_UNK alSndpSetPan(M2C_UNK *, M2C_UNK);           /* extern */
M2C_UNK alSndpSetVol(M2C_UNK *, s16);               /* extern */
M2C_UNK alSndpStop(M2C_UNK *);                      /* extern */
M2C_UNK func_80118370(s32, M2C_UNK);                /* extern */
extern void *D_8001E598;
extern s32 D_8004AE90;
extern M2C_UNK D_8004DAEC;

typedef struct {
    u32 m0;
    s16 m4;
    char pad6[0x2];
    s32 m8;
    s32 mC;
    s16 m10;
    u16 m12;
    s16 m14;
    s16 m16;
    s16 m18;
    u16 m1A;
    s16 m1C;
    u16 m1E;
    s16 m20;
} Rec_func_80107E64_D_8004DA90;
extern Rec_func_80107E64_D_8004DA90 D_8004DA90;
typedef struct {
    char pad0[0x8];
    void *m8;
    char padC[0x6];
    u16 m12;
    s16 m14;
} Rec_func_80107E64_var_v0;
typedef struct {
    char pad0[0xC];
    s16 mC;
    u16 mE;
} Rec_func_80107E64_temp_v1_2;
typedef struct {
    f32 m0;
    f32 m4;
} Rec_func_80107E64_D_8004DF10;
extern Rec_func_80107E64_D_8004DF10 D_8004DF10;
typedef struct {
    s32 m0;
    s32 m4;
    s8 m8;
    char pad9[0x3];
    s32 mC;
} Rec_func_80107E64_D_8004DAC0;
extern Rec_func_80107E64_D_8004DAC0 D_8004DAC0;
typedef struct {
    char pad0[0x4];
    s32 m4;
} Rec_func_80107E64_D_8001E598;

void func_80107E64(void) {
    s32 unset_v0;
    s32 sp10;
    f32 var_fv0f;
    s16 temp_s1_2;
    s16 temp_v0_3;
    s16 temp_v1;
    s16 var_s0;
    s32 temp_s1;
    s32 temp_v0;
    s32 var_s3;
    u16 temp_v0_2;
    u32 *var_v0;
    u32 var_v0_2;
    void *temp_v1_2;

    switch (D_8004DA90.m0) {
    case 0:
        if (D_8004DA90.m8 != 0) {
            if (D_8004DA90.m16 != -1) {
                temp_v1 = D_8004DA90.m18;
                var_v0 = &D_8004DA90;
                if (temp_v1 == -1) {
                    D_8004DA90.m18 = (s16) (u16) D_8004DA90.m16;
                    D_8004DA90.m1C = temp_v1;
                    D_8004DA90.m1A = (u16) D_8004DA90.m12;
                    goto block_6;
                }
            } else {
block_6:
                var_v0 = &D_8004DA90;
            }
            M2C_FIELD((((Rec_func_80107E64_var_v0 *) var_v0)->m8), s32 *, 4) = 0;
            temp_v1_2 = (((Rec_func_80107E64_var_v0 *) var_v0)->m8);
            var_s0 = (((Rec_func_80107E64_temp_v1_2 *) temp_v1_2)->mC);
            (((Rec_func_80107E64_var_v0 *) var_v0)->m14) = 0;
            (((Rec_func_80107E64_var_v0 *) var_v0)->m8) = NULL;
            (((Rec_func_80107E64_var_v0 *) var_v0)->m12) = (u16) (((Rec_func_80107E64_temp_v1_2 *) temp_v1_2)->mE);
            goto block_10;
        }
        var_s0 = D_8004DA90.m18;
        if (D_8004DA90.m18 != -1) {
            D_8004DA90.m16 = (s16) (u16) D_8004DA90.m18;
            D_8004DA90.m18 = -1;
            D_8004DA90.m14 = 1;
            D_8004DA90.m1C = -1;
            D_8004DA90.m12 = (u16) D_8004DA90.m1A;
block_10:
            func_80104BC0(&D_8004AE90, (s32) var_s0);
            temp_s1 = func_80104A14(D_8004AE90 + (var_s0 * 0xC)) + D_8004AE90;
            temp_v0 = func_80106874(D_8004DA90.mC);
            D_8004DA90.mC = temp_v0;
            func_80106848((u32) temp_v0, temp_s1 + 8);
            func_80118370(D_8004DA90.mC, unset_v0);
            D_8004DA90.m0 = 4;
            return;
        }
    default:
        return;
    case 1:
        func_8010FD60(&D_8004DAEC, D_8004DA90.m4);
        if (func_8011B5BC() == 0) {
            alSndpStop(&D_8004DAEC);
            D_8004DA90.m0 = 2;
        }
        if (D_8004DA90.m14 != 0) {
            var_s3 = (s32) ((f32) (s16) D_8004DA90.m12 * D_8004DF10.m4);
            if (D_8004DA90.m1C != -1) {
                temp_v0_2 = D_8004DA90.m1E - 1;
                D_8004DA90.m1E = temp_v0_2;
                if ((temp_v0_2 << 0x10) <= 0) {
                    D_8004DA90.m20 = 1;
                    D_8004DA90.m1E = 0U;
                    D_8004DA90.m0 = 3;
                }
                if (D_8004DA90.m1C != 0) {
                    var_s3 = (s32) ((f32) var_s3 * ((f32) (s16) D_8004DA90.m1E / (f32) D_8004DA90.m1C));
                } else {
                    var_s3 = 0;
                }
            }
        } else {
            var_s3 = (s32) ((f32) (s16) D_8004DA90.m12 * D_8004DF10.m0);
        }
        if (var_s3 != D_8004DA90.m10) {
            D_8004DA90.m10 = (s16) var_s3;
            alSndpSetVol(&D_8004DAEC, (s16) var_s3);
        }
        if (D_8004DA90.m8 != 0) {
            D_8004DA90.m0 = 3;
            return;
        }
        break;
    case 3:
        if (func_8011B5BC() != 0) {
            func_8010FD60(&D_8004DAEC, D_8004DA90.m4);
            alSndpStop(&D_8004DAEC);
            var_v0_2 = 2;
block_44:
            D_8004DA90.m0 = var_v0_2;
        } else {
            D_8004DA90.m16 = -1;
            D_8004DA90.m0 = 0;
            return;
        }
        break;
    case 2:
        func_8010FD60(&D_8004DAEC, D_8004DA90.m4);
        if (func_8010F130(&D_8004DAEC) == 0) {
            if ((D_8004DA90.m14 != 0) && (D_8004DA90.m8 == 0)) {
                temp_s1_2 = D_8004DA90.m18;
                if (temp_s1_2 == -1) {
                    if (D_8004DA90.m20 != temp_s1_2) {
                        D_8004DA90.m20 = (s16) ((u16) D_8004DA90.m20 - 1);
                    }
                    if (D_8004DA90.m20 != 0) {
                        func_8011B460((s32 *) D_8004DA90.mC, 0x5622U, &sp10);
                        alSndpPlay(&D_8004DAEC);
                        D_8004DA90.m0 = 1;
                        return;
                    }
                    func_8011B5CC();
                    func_8010F0E0(&D_8004DAEC, D_8004DA90.m4);
                    D_8004DA90.m16 = temp_s1_2;
                    D_8004DA90.m0 = 0;
                    return;
                }
            }
            func_8011B5CC();
            func_8010F0E0(&D_8004DAEC, D_8004DA90.m4);
            D_8004DA90.m0 = 0;
            return;
        }
        break;
    case 4:
        D_8004DAC0.m4 = 0;
        D_8004DAC0.m8 = 2;
        D_8004DAC0.mC = 0;
        D_8004DAC0.m0 = (s32) D_8004DA90.mC;
        (((Rec_func_80107E64_D_8001E598 *) D_8001E598)->m4) = func_8011B460((s32 *) D_8004DA90.mC, 0x5622U, &sp10);
        temp_v0_3 = func_8010F020(&D_8004DAEC, &D_8001E598);
        D_8004DA90.m4 = temp_v0_3;
        if (temp_v0_3 >= 0) {
            func_8010FD60(&D_8004DAEC, temp_v0_3);
            if (D_8004DA90.m14 != 0) {
                alSndpSetPitch(&D_8004DAEC, 0.5f);
                var_fv0f = D_8004DF10.m4;
            } else {
                alSndpSetPitch(&D_8004DAEC, 0.35355678f);
                var_fv0f = D_8004DF10.m0;
            }
            D_8004DA90.m10 = (s16) (s32) ((f32) (s16) D_8004DA90.m12 * var_fv0f);
            alSndpSetVol(&D_8004DAEC, D_8004DA90.m10);
            alSndpSetPan(&D_8004DAEC, 0x3F);
            alSndpPlay(&D_8004DAEC);
            var_v0_2 = 1;
            goto block_44;
        }
        break;
    }
}
