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

M2C_UNK func_8022265C(s32);                         /* extern */
M2C_UNK func_80231380();      /* extern */
M2C_UNK func_802315A0(void *, void *);              /* extern */
M2C_UNK func_802339EC();                            /* extern */
void *func_80233CD8();                 /* extern */
M2C_UNK func_802D0614(s32, s32, void *, void *);    /* extern */
s32 func_802D0868(void *);                          /* extern */
M2C_UNK func_802D1834(void);             /* extern */
extern volatile s32 D_800458D0;
extern u16 D_800458E2;
extern s32 D_8005E9C8;
extern s32 D_8005E9DC;
extern void *D_8005E9EC;
extern void *D_8005E9F0;
extern s32 D_8005E9F8;
extern s32 D_8005EA08;
extern s32 D_8005EA0C;
extern void *D_80061A10;
extern s32 D_8007BEF0;
extern M2C_UNK D_8007BEF8;
extern M2C_UNK D_8007BF00;
extern M2C_UNK D_8007BF08;
extern M2C_UNK D_8007BF10;
extern M2C_UNK D_8007BF18;
extern M2C_UNK D_8007BF28;
extern M2C_UNK D_8007BF30;

typedef struct { u8 pad_0[0x12]; u16 f12; s32 f14; s32 f18; s32 f1C; s32 f20; s32 f24; s32 f28; u8 pad_2C[0xC]; u16 f38; u16 f3A; u8 pad_3C[0x2]; s8 f3E; } PtrRec_D_80061A10;
typedef struct { u8 pad_0[0x10]; s32 f10; void * f14; u8 pad_18[0x4]; u16 f1C; } PtrRec_temp_a2_2;
typedef struct {
    char pad0[0x6C];
    void *m6C;
} Rec_func_802D0B28_temp_v0_4;

typedef struct {
    char pad0[0x3E];
    u8 m3E;
} Rec_func_802D0B28_temp_v0_3;
typedef struct {
    char pad0[0x3E];
    u8 m3E;
} Rec_func_802D0B28_temp_v0;
typedef struct {
    char pad0[0x64];
    void *m64;
    char pad68[0x4];
    void *m6C;
} Rec_func_802D0B28_temp_v0_2;
typedef struct {
    char pad0[0x14];
    s32 m14;
    s32 m18;
    s32 m1C;
    s32 m20;
    s32 m24;
    s32 m28;
    char pad2C[0x12];
    s8 m3E;
} Rec_func_802D0B28_temp_a1;
typedef struct {
    char pad0[0x3E];
    u8 m3E;
} Rec_func_802D0B28_temp_v0_5;
typedef struct {
    char pad0[0x64];
    void *m64;
    char pad68[0x4];
    void *m6C;
} Rec_func_802D0B28_temp_v0_6;
typedef struct {
    char pad0[0x14];
    void *m14;
} Rec_func_802D0B28_temp_v1_4;
typedef struct {
    char pad0[0x10];
    s32 m10;
    char pad14[0x8];
    u16 m1C;
} Rec_func_802D0B28_D_8005E9F0;

s32 func_802D0B28(s32 arg0, s32 arg1, u8 arg2) {
    u16 __repair_narrow_0;
    s32 entry10;
    void *mode_one_destination;
    s32 temp_a2;
    s32 temp_s0;
    s32 temp_v0_8;
    s32 var_a0;
    s32 var_v0;
    u8 temp_v1;
    u8 temp_v1_2;
    u8 temp_v1_3;
    void *temp_a1;
    void *temp_a2_2;
    void *temp_a2_2_1;
    void *temp_s3;
    void *temp_v0;
    void *temp_v0_2;
    void *temp_v0_3;
    void *temp_v0_4;
    void *temp_v0_5;
    void *temp_v0_6;
    void *temp_v0_7;
    void *temp_v1_4;
    s32 temp2;
    s32 temp3;
    s32 sep_temp3;
    s32 temp4;
    void *temp5;

    temp_s3 = D_8005E9EC;
    temp_a2 = arg2;
    if (temp_a2 == 1) goto mode_one;
    if (temp_a2 < 2) {
        if (temp_a2 == 0) goto mode_zero;
        return 0;
    }
    if (temp_a2 != 2) return 0;
            temp5 = M2C_FIELD(((arg1 * 0x28) + D_8007BEF0), void **, 0x20);
            temp_v0_3 = temp5;
            if (temp_v0_3 != NULL) {
                temp_v1_2 = (((Rec_func_802D0B28_temp_v0_3 *) temp_v0_3)->m3E);
                temp4 = (s32) temp_v1_2;
                temp3 = temp4;
                if (temp3 < 3) {
                    if (temp_v1_2 == 0) {
                        goto block_9;
                    }
                    goto block_26;
                }
            }
block_9:
            temp_v0_4 = func_80233CD8(arg0, arg1);
            D_8005E9EC = temp_v0_4;
            if (temp_v0_4 == NULL) {
                block_10:
                D_8005E9EC = temp_s3;
                goto block_32;
            }
            temp_a2_2 = (((Rec_func_802D0B28_temp_v0_4 *) temp_v0_4)->m6C);
            D_80061A10 = NULL;
            D_8005EA0C = arg1;
            D_8005E9C8 = 0;
            D_8005EA08 = 0;
            D_8005E9F8 = 0;
            D_8005E9DC = 0;
            D_8005E9F0 = temp_a2_2;
            return 1;

mode_zero:
            temp_v0 = M2C_FIELD(((arg1 * 0x28) + D_8007BEF0), void **, 0x20);
            if (temp_v0 != NULL) {
                temp_v1 = (((Rec_func_802D0B28_temp_v0 *) temp_v0)->m3E);
                var_v0 = 0;
                if (temp_v1 == 0) {
                /* Duplicate return node #33. Try simplifying control flow for better match */
                return var_v0;
            }
                else {
                    if (temp_v1 != 3) {
                        temp_v0_2 = func_80233CD8(arg0, arg1);
                        D_8005E9EC = temp_v0_2;
                        if (temp_v0_2 == NULL) {
                            D_8005E9EC = temp_s3;
                            goto block_32;
                        }
                        D_8005EA0C = arg1;
                        temp_a2_2_1 = (((Rec_func_802D0B28_temp_v0_2 *) temp_v0_2)->m6C);
                        temp_a1 = (((Rec_func_802D0B28_temp_v0_2 *) temp_v0_2)->m64);
                        D_8005E9F0 = temp_a2_2_1;
                        D_80061A10 = temp_a1;
                        ((PtrRec_temp_a2_2 *) temp_a2_2_1)->f14 = temp_a1;
                        D_800458D0 = (s32) M2C_FIELD(((arg1 * 0x28) + D_8007BEF0), s8 *, 0x1C);
                        (((Rec_func_802D0B28_temp_a1 *) temp_a1)->m18) = (s32) (&D_8007BEF8)[D_800458D0];
                        (((Rec_func_802D0B28_temp_a1 *) temp_a1)->m14) = (s32) (&D_8007BF00)[D_800458D0];
                        (((Rec_func_802D0B28_temp_a1 *) temp_a1)->m1C) = (s32) (&D_8007BF08)[D_800458D0];
                        (((Rec_func_802D0B28_temp_a1 *) temp_a1)->m20) = (s32) (&D_8007BF10)[D_800458D0];
                        (((Rec_func_802D0B28_temp_a1 *) temp_a1)->m24) = (s32) (&D_8007BF28)[D_800458D0];
                        (((Rec_func_802D0B28_temp_a1 *) temp_a1)->m28) = (s32) (&D_8007BF30)[D_800458D0];
                        ((PtrRec_temp_a2_2 *) temp_a2_2_1)->f10 = (s32) (&D_8007BF18)[D_800458D0];
                        ((PtrRec_temp_a2_2 *) temp_a2_2_1)->f1C = (u16) D_800458E2;
                        (((Rec_func_802D0B28_temp_a1 *) temp_a1)->m3E) = 2;
                        D_8005E9C8 = ((PtrRec_D_80061A10 *) D_80061A10)->f24;
                        D_8005EA08 = (s32) ((PtrRec_D_80061A10 *) D_80061A10)->f38;
                        D_8005E9F8 = ((PtrRec_D_80061A10 *) D_80061A10)->f28;
                        D_8005E9DC = (s32) ((PtrRec_D_80061A10 *) D_80061A10)->f3A;
                        if (((PtrRec_D_80061A10 *) D_80061A10)->f12 == 0) {
                            do { func_80231380(D_80061A10, D_80061A10 + 0xC, temp_a2_2_1); } while (0);
                            {
func_802315A0(D_80061A10, D_80061A10);
func_802339EC();
return 1;
}
                        }
                        goto block_31;
                    }
                    goto block_32;
                }}
            goto block_32;

mode_one:
    temp3 = D_8007BEF0;
    var_a0 = arg1 * 0x28;
    sep_temp3 = var_a0 + temp3; temp3 = sep_temp3;
    temp_v0_5 = M2C_FIELD(temp3, void **, 0x20);
    if (temp_v0_5 != NULL) {
        temp_v1_3 = (((Rec_func_802D0B28_temp_v0_5 *) temp_v0_5)->m3E);
        if (temp_v1_3 != 0) {
            temp2 = (s32) temp_v1_3;
            if (temp2 >= 3) {
                temp_s0 = var_a0;
                if (temp_v1_3 == 3) {
                    do {
                        do { func_8022265C(var_a0); } while (0);
                        var_a0 = arg0;
                    } while (M2C_FIELD(M2C_FIELD((temp_s0 + D_8007BEF0), void **, 0x20), u8 *, 0x3E) == 3);
                    goto block_25;
                }
                goto block_27;
            }
block_25:
block_26:
            return func_802D0B28(arg0, arg1, 0);
        }
block_27:
        func_802D1834();
        temp_v0_6 = func_80233CD8(arg0, arg1);
        D_8005E9EC = temp_v0_6;
        if (temp_v0_6 != NULL) {
            temp_v1_4 = (((Rec_func_802D0B28_temp_v0_6 *) temp_v0_6)->m6C);
            D_8005EA0C = arg1;
            temp_v0_7 = (((Rec_func_802D0B28_temp_v0_6 *) temp_v0_6)->m64);
            D_8005E9F0 = temp_v1_4;
            D_80061A10 = temp_v0_7;
            (((Rec_func_802D0B28_temp_v1_4 *) temp_v1_4)->m14) = temp_v0_7;
            temp_v0_8 = func_802D0868(temp_v0_6);
            ((PtrRec_D_80061A10 *) D_80061A10)->f18 = (s32) ((u32 *) &D_8007BEF8)[temp_v0_8];
            mode_one_destination = D_8005E9F0;
            ((PtrRec_D_80061A10 *) D_80061A10)->f14 = (s32) ((u32 *) &D_8007BF00)[temp_v0_8];
            ((PtrRec_D_80061A10 *) D_80061A10)->f1C = (s32) ((u32 *) &D_8007BF08)[temp_v0_8];
            ((PtrRec_D_80061A10 *) D_80061A10)->f20 = (s32) ((u32 *) &D_8007BF10)[temp_v0_8];
            ((PtrRec_D_80061A10 *) D_80061A10)->f24 = (s32) ((u32 *) &D_8007BF28)[temp_v0_8];
            ((PtrRec_D_80061A10 *) D_80061A10)->f28 = (s32) ((u32 *) &D_8007BF30)[temp_v0_8];
            entry10 = (s32) ((u32 *) &D_8007BF18)[temp_v0_8];
            __repair_narrow_0 = D_800458E2;
            (((Rec_func_802D0B28_D_8005E9F0 *) mode_one_destination)->m1C) = __repair_narrow_0;
            (((Rec_func_802D0B28_D_8005E9F0 *) mode_one_destination)->m10) = entry10;
            D_8005E9C8 = ((PtrRec_D_80061A10 *) D_80061A10)->f24;
            D_8005EA08 = (s32) ((PtrRec_D_80061A10 *) D_80061A10)->f38;
            D_8005E9F8 = ((PtrRec_D_80061A10 *) D_80061A10)->f28;
            D_8005E9DC = (s32) ((PtrRec_D_80061A10 *) D_80061A10)->f3A;
            func_802D0614(arg1, temp_v0_8, D_80061A10, mode_one_destination);
            ((PtrRec_D_80061A10 *) D_80061A10)->f3E = 2;
            var_v0 = 1;
            if (((PtrRec_D_80061A10 *) D_80061A10)->f12 == 0) {
                func_80231380(D_80061A10, D_80061A10 + 0xC);

                func_802315A0(D_80061A10, D_80061A10);
                func_802339EC();
block_31:
                return 1;
            }
            /* Duplicate return node #33. Try simplifying control flow for better match */
            return var_v0;
        }
        goto block_10;
    }
block_32:
    var_v0 = 0;
    return var_v0;
}
