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

M2C_UNK func_8011365C(M2C_UNK *, s32);              /* extern */
s32 func_8021D4C0();                                /* extern */
void *func_8021E344(s32);                           /* extern */
s32 func_8021E37C(s16);                             /* extern */
s32 func_802228F0(void *, M2C_UNK *);               /* extern */
s32 func_802262A4(void *, s32, s32, s16);           /* extern */
M2C_UNK func_80226B74();                            /* extern */
extern void *D_8005387C;
extern void *D_80056998;
extern void *D_800569A4;
extern u16 D_800591F0;
extern u16 D_800591F2;
extern u16 D_800591F4;
extern s16 D_80059400;
extern s16 D_80059402;
extern s16 D_80059404;
extern M2C_UNK D_80059410;
extern s16 D_8005941C;
extern void *D_8005EA2C;
extern s32 D_80061A10;

typedef struct {
    s32 m0;
    void *m4;
} Rec_func_80226BCC_temp_v1;
typedef struct {
    s32 m0;
    s32 m4;
} Rec_func_80226BCC_temp_v0_2;
typedef struct {
    s32 m0;
    void *m4;
} Rec_func_80226BCC_temp_v1_2;
typedef struct {
    s32 m0;
    s32 m4;
} Rec_func_80226BCC_temp_v0_3;
typedef struct {
    s32 m0;
    void *m4;
} Rec_func_80226BCC_temp_v1_3;
typedef struct {
    s32 m0;
    s32 m4;
} Rec_func_80226BCC_temp_v0_4;
typedef struct {
    char pad0[0x60];
    f32 m60;
    f32 m64;
    f32 m68;
} Rec_func_80226BCC_D_8005EA2C;

void func_80226BCC(void) {
    void *p8005EA2C_2;
    void *p8005EA2C;
    char sp10[0x40];
    s32 temp_s2;
    s32 temp_v0;
    s32 var_s0;
    void *temp_v0_2;
    void *temp_v0_3;
    void *temp_v0_4;
    void *temp_v1;
    void *temp_v1_2;
    void *temp_v1_3;

    temp_s2 = D_80061A10;
    if ((func_802228F0(D_8005EA2C + 0x3C, sp10) == 0) || (temp_v0 = func_8021D4C0(), (temp_v0 == 0))) {
        func_80226B74();
        return;
    }
    func_8011365C(sp10, temp_v0);
    var_s0 = func_8021E37C(D_8005941C);
    if (var_s0 != 0) {
        if (D_800591F0 != 0) {
            temp_v0_2 = func_8021E344(D_800591F0 + 3);
            if (temp_v0_2 != NULL) {
                temp_v1 = D_8005387C;
                D_8005387C += 8;
                (((Rec_func_80226BCC_temp_v1 *) temp_v1)->m0) = 0xDE000000;
                (((Rec_func_80226BCC_temp_v1 *) temp_v1)->m4) = temp_v0_2;
                (((Rec_func_80226BCC_temp_v0_2 *) temp_v0_2)->m0) = 0xDA380000;
                (((Rec_func_80226BCC_temp_v0_2 *) temp_v0_2)->m4) = temp_v0;
                var_s0 = func_802262A4(temp_v0_2 + 8, var_s0, temp_s2, D_80059400);
                goto block_7;
            }
        } else {
block_7:
            if (D_800591F2 != 0) {
                temp_v0_3 = func_8021E344(D_800591F2 + 3);
                if (temp_v0_3 != NULL) {
                    temp_v1_2 = D_80056998;
                    D_80056998 += 8;
                    (((Rec_func_80226BCC_temp_v1_2 *) temp_v1_2)->m0) = 0xDE000000;
                    (((Rec_func_80226BCC_temp_v1_2 *) temp_v1_2)->m4) = temp_v0_3;
                    (((Rec_func_80226BCC_temp_v0_3 *) temp_v0_3)->m0) = 0xDA380000;
                    (((Rec_func_80226BCC_temp_v0_3 *) temp_v0_3)->m4) = temp_v0;
                    var_s0 = func_802262A4(temp_v0_3 + 8, var_s0, temp_s2, D_80059402);
                    goto block_10;
                }
            } else {
block_10:
                if (D_800591F4 != 0) {
                    temp_v0_4 = func_8021E344(D_800591F4 + 3);
                    if (temp_v0_4 != NULL) {
                        temp_v1_3 = D_800569A4;
                        D_800569A4 += 8;
                        (((Rec_func_80226BCC_temp_v1_3 *) temp_v1_3)->m0) = 0xDE000000;
                        (((Rec_func_80226BCC_temp_v1_3 *) temp_v1_3)->m4) = temp_v0_4;
                        (((Rec_func_80226BCC_temp_v0_4 *) temp_v0_4)->m0) = 0xDA380000;
                        (((Rec_func_80226BCC_temp_v0_4 *) temp_v0_4)->m4) = temp_v0;
                        func_802262A4(temp_v0_4 + 8, var_s0, temp_s2, D_80059404);
                        goto block_13;
                    }
                } else {
block_13:
                    (((Rec_func_80226BCC_D_8005EA2C *) D_8005EA2C)->m60) = (f32) ((((Rec_func_80226BCC_D_8005EA2C *) D_8005EA2C)->m60) - M2C_FIELD(&D_80059410, f32 *, 0));
                    do {
                        p8005EA2C_2 = D_8005EA2C;
                        p8005EA2C = p8005EA2C_2;
                        (((Rec_func_80226BCC_D_8005EA2C *) p8005EA2C)->m64) = (f32) ((((Rec_func_80226BCC_D_8005EA2C *) p8005EA2C)->m64) - M2C_FIELD(&D_80059410, f32 *, 4));
                    } while (0);
                    do {
                        p8005EA2C_2 = D_8005EA2C;
                        p8005EA2C = p8005EA2C_2;
                        (((Rec_func_80226BCC_D_8005EA2C *) p8005EA2C)->m68) = (f32) ((((Rec_func_80226BCC_D_8005EA2C *) p8005EA2C)->m68) - M2C_FIELD(&D_80059410, f32 *, 8));
                    } while (0);
                }
            }
        }
    }
}
