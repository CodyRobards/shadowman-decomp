/* machine draft (m2c) for sn-n64-272-0006 -G0 -mips3 -O2 -mgas -meb -mhard-float -fno-strength-reduce, tried by autopilot */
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

f32 func_8022EBE8(f32);                             /* extern */
M2C_UNK func_8023F58C(M2C_UNK *, f32 *, void *);    /* extern */
M2C_UNK func_8023F818(M2C_UNK *, f32);          /* extern */
M2C_UNK func_8023FA1C(f32 *, f32 *, M2C_UNK *);     /* extern */
f32 func_8025D960(f32 *);                           /* extern */
M2C_UNK func_802A6808(void *);                      /* extern */
extern M2C_UNK D_8007DB78;
extern M2C_UNK D_8007DB88;

typedef struct { f32 __repair_v[3]; } __repair_vec3;
typedef struct {
    char pad0[0x8];
    void *m8;
    void *mC;
    char pad10[0x20];
    f32 m30;
    char pad34[0x10];
    s32 m44;
    char pad48[0x6];
    u16 m4E;
    u8 m50;
    s8 m51;
    char pad52[0x2];
    f32 m54;
    f32 m58;
    f32 m5C;
    f32 m60;
    f32 m64;
    f32 m68;
    f32 m6C;
    f32 m70;
    f32 m74;
} Rec_func_802AAFC8_arg0;
typedef struct {
    char pad0[0xC];
    f32 mC;
    f32 m10;
    f32 m14;
} Rec_func_802AAFC8_temp_s1_2;
typedef struct {
    char pad0[0xC];
    f32 mC;
    f32 m10;
    f32 m14;
} Rec_func_802AAFC8_temp_s0;
typedef struct {
    char pad0[0x264];
    u32 m264;
} Rec_func_802AAFC8_var_s5;
typedef struct {
    char pad0[0x14];
    f32 m14;
} Rec_func_802AAFC8___base_D_8007DB78;
typedef struct {
    char pad0[0x4];
    void *m4;
} Rec_func_802AAFC8_sp48;

void func_802AAFC8(void *arg0) {
    M2C_UNK *__base_D_8007DB78;
    f32 k_0p97814;
    f32 sp10[3];
    f32 sp20;
    f32 sp24;
    f32 sp28;
    M2C_UNK sp30;
    u32 sp40;
    void *sp48;
    void *sp44;
    M2C_UNK (*temp_v0_4)(void *);
    f32 *var_v0;
    f32 temp_f0;
    f32 temp_f20;
    f32 var_f1;
    s32 temp_s1;
    s32 var_fp;
    s32 var_s2;
    s8 temp_v1;
    u16 temp_v0_2;
    u32 temp_t1;
    u32 temp_v0;
    void *temp_s0;
    void *temp_s1_2;
    void *temp_t0;
    
    void *var_s5;
    void *var_s7;
    f32 temp;
    void *temp2;
    u32 temp3;

    sp40 = 0;
    var_fp = 0;
    sp44 = (((Rec_func_802AAFC8_arg0 *) arg0)->m8);
    temp_t0 = (((Rec_func_802AAFC8_arg0 *) arg0)->mC);
    sp48 = temp_t0;
    temp = *(f32 *)0x2164F4;
    temp_f20 = temp;
    var_s5 = temp_t0;
    var_s7 = temp_t0;
    do {
        if (temp_t0 != NULL) {
            var_s2 = 9;
            do {
                temp_s1 = var_s2 * 3;
                var_s2 -= 1;
                temp2 = temp_t0 + var_fp;
                temp_s0 = temp2 + (var_s2 * 0xC);
                (((Rec_func_802AAFC8_temp_s1_2 *) (temp_t0 + ((temp_s1 * 4) + var_fp)))->mC) = (f32) ((((Rec_func_802AAFC8_temp_s0 *) temp_s0)->mC) + func_8022EBE8(temp_f20));
                (((Rec_func_802AAFC8_temp_s1_2 *) (temp_t0 + ((temp_s1 * 4) + var_fp)))->m10) = (f32) ((((Rec_func_802AAFC8_temp_s0 *) temp_s0)->m10) + func_8022EBE8(temp_f20));
                (((Rec_func_802AAFC8_temp_s1_2 *) (temp_t0 + ((temp_s1 * 4) + var_fp)))->m14) = (f32) ((((Rec_func_802AAFC8_temp_s0 *) temp_s0)->m14) + func_8022EBE8(temp_f20));
            } while (var_s2 != 0);
            (*(__repair_vec3 *) ((s8 *) (var_s7) + 0xC)) = (*(__repair_vec3 *) ((s8 *) (arg0) + 0x54));
            temp_v0 = (((Rec_func_802AAFC8_var_s5 *) var_s5)->m264) + 1;
            (((Rec_func_802AAFC8_var_s5 *) var_s5)->m264) = temp_v0;
            if (temp_v0 >= 0xBU) {
                (((Rec_func_802AAFC8_var_s5 *) var_s5)->m264) = 0xAU;
            }
        }
        var_s5 += 4;
        var_s7 += 0x78;
        var_fp += 0x78;
        temp3 = sp40 + 1;
        temp_t1 = temp3;
        sp40 = temp_t1;
    } while (temp_t1 < 5U);
    if (!((((Rec_func_802AAFC8_arg0 *) arg0)->m50) & 4)) {
        do { do { func_802A6808(arg0); } while (0); } while (0);
        var_v0 = &D_8007DB88 + 4;
        if (M2C_FIELD((((((Rec_func_802AAFC8_arg0 *) arg0)->m44) * 0x50) + M2C_FIELD((((Rec_func_802AAFC8_arg0 *) arg0)->m8), s32 *, 8)), u8 *, 0x33) & 1) {
            (((Rec_func_802AAFC8_arg0 *) arg0)->m70) = (f32) ((((Rec_func_802AAFC8_arg0 *) arg0)->m70) - (M2C_FIELD(&D_8007DB88, f32 *, 4) * *(f32 *)0x2164F8));
        } else {
            goto block_23;
        }
    } else {
        temp_v1 = (((Rec_func_802AAFC8_arg0 *) arg0)->m51);
        if (temp_v1 == 0) {
            __base_D_8007DB78 = &D_8007DB78;
            (((Rec_func_802AAFC8_arg0 *) arg0)->m54) = (f32) ((((Rec_func_802AAFC8_arg0 *) arg0)->m54) + ((((Rec_func_802AAFC8_arg0 *) arg0)->m6C) * (((Rec_func_802AAFC8___base_D_8007DB78 *) __base_D_8007DB78)->m14)));
            (((Rec_func_802AAFC8_arg0 *) arg0)->m58) = (f32) ((((Rec_func_802AAFC8_arg0 *) arg0)->m58) + ((((Rec_func_802AAFC8_arg0 *) arg0)->m70) * (((Rec_func_802AAFC8___base_D_8007DB78 *) __base_D_8007DB78)->m14)));
            (((Rec_func_802AAFC8_arg0 *) arg0)->m5C) = (f32) ((((Rec_func_802AAFC8_arg0 *) arg0)->m5C) + ((((Rec_func_802AAFC8_arg0 *) arg0)->m74) * (((Rec_func_802AAFC8___base_D_8007DB78 *) __base_D_8007DB78)->m14)));
            sp10[0] = (((Rec_func_802AAFC8_arg0 *) arg0)->m60) - (((Rec_func_802AAFC8_arg0 *) arg0)->m54);
            sp10[1] = (((Rec_func_802AAFC8_arg0 *) arg0)->m64) - (((Rec_func_802AAFC8_arg0 *) arg0)->m58);
            sp10[2] = (((Rec_func_802AAFC8_arg0 *) arg0)->m68) - (((Rec_func_802AAFC8_arg0 *) arg0)->m5C);
            if (*(f32 *)0x2164FC < func_8025D960(sp10)) {
                var_v0 = &D_8007DB88 + 4;
                k_0p97814 = 0.97814f;
                if ((((Rec_func_802AAFC8_arg0 *) arg0)->m4E) == 0) {
                    sp20 = (((Rec_func_802AAFC8_arg0 *) arg0)->m6C);
                    sp24 = (((Rec_func_802AAFC8_arg0 *) arg0)->m70);
                    sp28 = (((Rec_func_802AAFC8_arg0 *) arg0)->m74);
                    func_8025D960(&sp20);
                    func_8023FA1C(&sp20, sp10, &sp30);
                    func_8023F818(&sp30, k_0p97814);
                    do { do { func_8023F58C(&sp30, &sp20, arg0 + 0x6C); } while (0); } while (0);
                    var_f1 = *(f32 *)0x216500;
                    goto block_22;
                }
            } else {
                temp_v0_2 = (((Rec_func_802AAFC8_arg0 *) arg0)->m4E);
                if (temp_v0_2 == 0) {
                    (((Rec_func_802AAFC8_arg0 *) arg0)->m4E) = (u16) (temp_v0_2 + 1);
                }
                goto block_23;
            }
        } else {
            var_v0 = &D_8007DB88 + 4;
            if ((temp_v1 == 1) && (sp48 != NULL)) {
                temp_s0 = (((Rec_func_802AAFC8_sp48 *) sp48)->m4);
                if (temp_s0 != NULL) {
                    (*(__repair_vec3 *) ((s8 *) (arg0) + 0x60)) = (*(__repair_vec3 *) ((s8 *) (temp_s0) + 0));
                }
                (((Rec_func_802AAFC8_arg0 *) arg0)->m54) = (f32) ((((Rec_func_802AAFC8_arg0 *) arg0)->m54) + ((((Rec_func_802AAFC8_arg0 *) arg0)->m6C) * (((Rec_func_802AAFC8___base_D_8007DB78 *) __base_D_8007DB78)->m14)));
                (((Rec_func_802AAFC8_arg0 *) arg0)->m58) = (f32) ((((Rec_func_802AAFC8_arg0 *) arg0)->m58) + ((((Rec_func_802AAFC8_arg0 *) arg0)->m70) * (((Rec_func_802AAFC8___base_D_8007DB78 *) __base_D_8007DB78)->m14)));
                (((Rec_func_802AAFC8_arg0 *) arg0)->m5C) = (f32) ((((Rec_func_802AAFC8_arg0 *) arg0)->m5C) + ((((Rec_func_802AAFC8_arg0 *) arg0)->m74) * (((Rec_func_802AAFC8___base_D_8007DB78 *) __base_D_8007DB78)->m14)));
                sp10[0] = (((Rec_func_802AAFC8_arg0 *) arg0)->m60) - (((Rec_func_802AAFC8_arg0 *) arg0)->m54);
                sp10[1] = (((Rec_func_802AAFC8_arg0 *) arg0)->m64) - (((Rec_func_802AAFC8_arg0 *) arg0)->m58);
                sp10[2] = (((Rec_func_802AAFC8_arg0 *) arg0)->m68) - (((Rec_func_802AAFC8_arg0 *) arg0)->m5C);
                if (*(f32 *)0x216504 < func_8025D960(sp10)) {
                    sp20 = (((Rec_func_802AAFC8_arg0 *) arg0)->m6C);
                    sp24 = (((Rec_func_802AAFC8_arg0 *) arg0)->m70);
                    sp28 = (((Rec_func_802AAFC8_arg0 *) arg0)->m74);
                    func_8025D960(&sp20);
                    func_8023FA1C(&sp20, sp10, &sp30);
                    func_8023F818(&sp30, 0.97814f);
                    do { do { func_8023F58C(&sp30, &sp20, arg0 + 0x6C); } while (0); } while (0);
                    var_f1 = *(f32 *)0x216508;
block_22:
                    (((Rec_func_802AAFC8_arg0 *) arg0)->m6C) = (f32) ((((Rec_func_802AAFC8_arg0 *) arg0)->m6C) * var_f1);
                    (((Rec_func_802AAFC8_arg0 *) arg0)->m70) = (f32) ((((Rec_func_802AAFC8_arg0 *) arg0)->m70) * var_f1);
                    (((Rec_func_802AAFC8_arg0 *) arg0)->m74) = (f32) ((((Rec_func_802AAFC8_arg0 *) arg0)->m74) * var_f1);
                }
block_23:
                var_v0 = &D_8007DB88 + 4;
            }
        }
    }
    temp_f0 = (((Rec_func_802AAFC8_arg0 *) arg0)->m30) - *var_v0;
    (((Rec_func_802AAFC8_arg0 *) arg0)->m30) = temp_f0;
    if (temp_f0 <= 0.0f) {
        (((Rec_func_802AAFC8_arg0 *) arg0)->m30) = 0.0f;
    }
    if ((((Rec_func_802AAFC8_arg0 *) arg0)->m30) <= 0.0f) {
        temp_v0_4 = M2C_FIELD(sp44, M2C_UNK (**)(void *), 0x18);
        if (temp_v0_4 != NULL) {
            do { do { temp_v0_4(arg0); } while (0); } while (0);
        }
    }
}
