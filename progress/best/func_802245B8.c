/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O1 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */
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
s32 func_802228F0(s32, M2C_UNK *);                  /* extern */
M2C_UNK func_802255D4(s32);                 /* extern */
M2C_UNK func_80225660(s32, void *);                 /* extern */
M2C_UNK func_802256EC(s32, void *);                 /* extern */
M2C_UNK func_80225910(s32);                         /* extern */
M2C_UNK func_802259B0(s32);                         /* extern */
M2C_UNK func_80225A50(s32);                         /* extern */
void *func_80238A54(void *, M2C_UNK *);             /* extern */
extern s32 D_8002C1B0;
extern void *D_8005387C;
extern void *D_80056998;
extern void *D_800569A4;
extern s32 D_8005EA2C;
extern s32 D_80069838;

typedef struct {
    char pad0[0x3C];
    u16 m3C;
    char pad3E[0x2];
    void *m40;
    void *m44;
    s32 m48;
    s32 m4C;
} Rec_func_802245B8_arg1;
typedef struct {
    s32 m0;
    s32 m4;
} Rec_func_802245B8_var_a1;
typedef struct {
    s32 m0;
    s32 m4;
} Rec_func_802245B8_temp_a0;
typedef struct {
    s32 m0;
    s32 m4;
    s32 m8;
} Rec_func_802245B8_var_a1_2;
typedef struct {
    s32 m0;
    void *m4;
    s32 m8;
} Rec_func_802245B8_D_8005387C;
typedef struct {
    char pad0[0x4];
    void *m4;
} Rec_func_802245B8_temp_v0_2;
typedef struct {
    s32 m0;
    void *m4;
    s32 m8;
} Rec_func_802245B8_D_80056998;
typedef struct {
    char pad0[0x4];
    void *m4;
} Rec_func_802245B8_temp_v0_3;
typedef struct {
    s32 m0;
    void *m4;
    s32 m8;
} Rec_func_802245B8_D_800569A4;
typedef struct {
    char pad0[0x4];
    s32 m4;
} Rec_func_802245B8_temp_v0_4;

void func_802245B8(void *unused, void *arg1) {
    void *p800569A4;
    void *p80056998;
    void *p8005387C_2;
    void *p8005387C;
    char sp10[0x40];
    s32 temp_v0;
    s32 var_s1;
    s32 var_s4;
    void *temp_a0;
    void *temp_v0_2;
    void *temp_v0_4;
    void *var_a1;
    void *var_s0;

    var_s4 = 0;
    var_s1 = 0;
    if (func_802228F0(D_8005EA2C + 0x3C, sp10) != 0) {
        temp_v0 = func_8021D4C0();
        if (temp_v0 != 0) {
            do { do { do { do { do { func_8011365C(sp10, temp_v0); } while (0); } while (0); } while (0); } while (0); } while (0);
            if (((((Rec_func_802245B8_arg1 *) arg1)->m3C) & 8) && (D_80069838 != 0)) {
                var_s0 = func_8021E344(D_80069838 + 6);
                if (var_s0 != NULL) {
                    var_a1 = func_80238A54(var_s0, sp10);
                    var_s4 = 0x38;
                    goto block_8;
                }
            } else {
                var_s0 = func_8021E344(4);
                var_a1 = var_s0;
                if (var_s0 != NULL) {
                    var_s1 = (var_s1 & ~0x38) | 0x38;
block_8:
                    if ((((Rec_func_802245B8_arg1 *) arg1)->m3C) & 1) {
                        var_s1 |= 7;
                    } else {
                        var_s4 |= 7;
                    }
                    { struct { s32 a; s32 b; } *cmd = (void *)var_a1;
                    cmd[0].a = 0xDB060004;
                    cmd[0].b = (s32) (((Rec_func_802245B8_arg1 *) arg1)->m4C);
                    var_a1 = &cmd[1]; }
                    if ((s32) (((Rec_func_802245B8_arg1 *) arg1)->m3C) & 0x80) {
                        temp_a0 = var_a1;
                        var_a1 += 8;
                        (((Rec_func_802245B8_temp_a0 *) temp_a0)->m0) = 0xDB060008;
                        (((Rec_func_802245B8_temp_a0 *) temp_a0)->m4) = (s32) D_8002C1B0;
                    }
                    (((Rec_func_802245B8_var_a1_2 *) var_a1)->m0) = 0xDA380000;
                    (((Rec_func_802245B8_var_a1_2 *) var_a1)->m4) = temp_v0;
                    (((Rec_func_802245B8_var_a1_2 *) var_a1)->m8) = 0xDF000000;
                    do { do { do { do { M2C_FIELD((var_a1 + 8), s32 *, 4) = *(s32 *)((s8 *)arg1 + 0x4C); } while (0); } while (0); } while (0); } while (0);
                    if (((s32) (((Rec_func_802245B8_arg1 *) arg1)->m3C) & 0x7F) == 1) {
                        if ((((Rec_func_802245B8_arg1 *) arg1)->m40) != NULL) {
                            do { do { func_802255D4(var_s4 & 0xFFFF); } while (0); } while (0);
                            do { do { do { do { func_80225910(var_s1 & 0xFFFF); } while (0); } while (0); } while (0); } while (0);
                            {
                                p8005387C_2 = D_8005387C;
                                p8005387C = p8005387C_2;
                                { void *__fence_p8005387C; { __fence_p8005387C = p8005387C; } temp_v0_2 = (void *)(__fence_p8005387C); temp_v0_2 = (void *)((char *)temp_v0_2 + (s32)(8)); }
                            }
                            p8005387C_2 = D_8005387C;
                            p8005387C = p8005387C_2;
                            (((Rec_func_802245B8_D_8005387C *) p8005387C)->m0) = 0xDE000000;
                            do {
                                p8005387C_2 = D_8005387C;
                                p8005387C = p8005387C_2;
                            } while (0);
                            (((Rec_func_802245B8_D_8005387C *) p8005387C)->m4) = var_s0;
                            p8005387C_2 = D_8005387C;
                            p8005387C = p8005387C_2;
                            (((Rec_func_802245B8_D_8005387C *) p8005387C)->m8) = 0xDE000000;
                            D_8005387C = temp_v0_2;
                            var_a1 = (((Rec_func_802245B8_arg1 *) arg1)->m40);
                            D_8005387C = temp_v0_2 + 8;
                            (((Rec_func_802245B8_temp_v0_2 *) temp_v0_2)->m4) = var_a1;
                        }
                        if ((((Rec_func_802245B8_arg1 *) arg1)->m44) != NULL) {
                            func_80225660(var_s4 & 0xFFFF, var_a1);
                            func_802259B0(var_s1 & 0xFFFF);
                            p80056998 = D_80056998;
                            temp_v0_2 = p80056998 + 8;
                            p80056998 = D_80056998;
                            (((Rec_func_802245B8_D_80056998 *) p80056998)->m0) = 0xDE000000;
                            do {
                                p80056998 = D_80056998;
                                (((Rec_func_802245B8_D_80056998 *) p80056998)->m4) = var_s0;
                            } while (0);
                            p80056998 = D_80056998;
                            (((Rec_func_802245B8_D_80056998 *) p80056998)->m8) = 0xDE000000;
                            D_80056998 = temp_v0_2;
                            var_a1 = (((Rec_func_802245B8_arg1 *) arg1)->m44);
                            D_80056998 = temp_v0_2 + 8;
                            (((Rec_func_802245B8_temp_v0_3 *) temp_v0_2)->m4) = var_a1;
                        }
                        if ((((Rec_func_802245B8_arg1 *) arg1)->m48) != 0) {
                            func_802256EC(var_s4 & 0xFFFF, var_a1);
                            func_80225A50(var_s1 & 0xFFFF);
                            do {
                                p800569A4 = D_800569A4;
                                temp_v0_4 = p800569A4 + 8;
                            } while (0);
                            p800569A4 = D_800569A4;
                            (((Rec_func_802245B8_D_800569A4 *) p800569A4)->m0) = 0xDE000000;
                            p800569A4 = D_800569A4;
                            (((Rec_func_802245B8_D_800569A4 *) p800569A4)->m4) = var_s0;
                            p800569A4 = D_800569A4;
                            (((Rec_func_802245B8_D_800569A4 *) p800569A4)->m8) = 0xDE000000;
                            D_800569A4 = temp_v0_4;
                            D_800569A4 = temp_v0_4 + 8;
                            (((Rec_func_802245B8_temp_v0_4 *) temp_v0_4)->m4) = (s32) (((Rec_func_802245B8_arg1 *) arg1)->m48);
                        }
                    }
                }
            }
        }
    }
}
