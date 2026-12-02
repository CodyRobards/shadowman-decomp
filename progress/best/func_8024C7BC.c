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

/* the jump table's data is not in the project: the switch below is cut where its jump was and its cases are not drafted (import the table's bytes, e.g. memory_regions.json for an overlay, and regenerate) */
M2C_UNK func_80107D8C(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK func_80109DB4(M2C_UNK);                     /* extern */
M2C_UNK func_8022B090();                            /* extern */
M2C_UNK func_8022B588(M2C_UNK *);                   /* extern */
M2C_UNK func_8023A0DC(f32, f32, M2C_UNK, f32 *, void *); /* extern */
f32 func_8023B800(M2C_UNK *, s32);                  /* extern */
M2C_UNK func_8023DF7C(M2C_UNK, M2C_UNK *, M2C_UNK, M2C_UNK, s32, s32); /* extern */
M2C_UNK func_8024C030(void *);                      /* extern */
M2C_UNK func_8025F15C(s16);                         /* extern */
M2C_UNK func_80263020(M2C_UNK *, f32 *, void *);    /* extern */
M2C_UNK func_8026E4CC(void *, M2C_UNK);             /* extern */
M2C_UNK func_802BAAF8(s32 *, M2C_UNK *, M2C_UNK);   /* extern */
extern u8 D_25EB34;
extern s8 D_8001FDF2;
extern s8 D_8002C1BC;
extern s32 D_8002D2B4;
extern u8 D_8002D424;
extern s32 D_8002DC60;
extern s32 D_80030C74;
extern s32 D_80045C40;
extern u16 D_8004DF18;
extern M2C_UNK D_80052770;
extern u8 *D_80052778;
extern s32 D_8006A588;
extern u8 D_8007335C;
extern s32 D_80073368;
extern s32 D_80074BB0;
extern M2C_UNK D_800751C8;
extern u8 D_800753E4;
extern void *D_80075510;
extern M2C_UNK D_80075518;
extern M2C_UNK D_8007558C;
extern M2C_UNK D_80075598;
extern s8 D_800755D9;
extern u8 D_8007DB98;
extern M2C_UNK D_8007DC30;
extern M2C_UNK jtbl_202EF8;
extern M2C_UNK jtbl_202F50;

typedef struct {
    char pad0[0x8];
    void *m8;
    char padC[0x8];
    s16 m14;
    s16 m16;
} Rec_func_8024C7BC_arg0;
typedef struct {
    char pad0[0x24];
    s32 m24;
    f32 m28;
    s32 m2C;
    char pad30[0x28];
    f32 m58;
    f32 m5C;
    f32 m60;
    char pad64[0xD];
    s8 m71;
} Rec_func_8024C7BC_temp_s0;
typedef struct {
    char pad0[0x16];
    s16 m16;
} Rec_func_8024C7BC_D_80075510;

u8 *func_8024C7BC(void *arg0) {
    f32 sp18[3];
    s32 sp28;
    f32 sp2C;
    s32 sp30;
    f32 temp_f12;
    f32 temp_f3;
    f32 temp_ret;
    s16 temp_a0;
    s16 temp_v0;
    s16 temp_v1_2;
    s32 temp_v1_3;
    u32 temp_v1;
    u8 *var_v0;
    void *temp_s0;

    temp_v1_2 = (((Rec_func_8024C7BC_arg0 *) arg0)->m16);
    temp_s0 = (((Rec_func_8024C7BC_arg0 *) arg0)->m8);
    var_v0 = &D_8007DB98;
    if (temp_v1_2 != 0x10) {
        var_v0 = (u8 *) D_8007DB98;
        if (var_v0 != (u8 *)1) {
            if (temp_v1_2 == 0) {
                temp_ret = func_8023B800(&D_8007558C, temp_s0 + 0x24);
                var_v0 = M2C_PTR_FROM_F32(u8 *, temp_ret);
                if (temp_ret < *(f32 *)0x202EEC) {
                    sp28 = (((Rec_func_8024C7BC_temp_s0 *) temp_s0)->m24);
                    sp2C = (((Rec_func_8024C7BC_temp_s0 *) temp_s0)->m28);
                    sp30 = (((Rec_func_8024C7BC_temp_s0 *) temp_s0)->m2C);
                    sp2C += *(f32 *)0x202EF0;
                    func_802BAAF8(&sp28, &D_8007558C, 0x3F800000);
                    var_v0 = &D_8007335C;
                    if (D_8006A588 == 0) {
                        D_8007335C = 0;
                        temp_v1 = D_80074BB0 - 1;
                        D_80073368 = (s32) (s16) D_8004DF18;
                        if (temp_v1 < 0x12U) {
                            return *(s32 *)((temp_v1 * 4) + &jtbl_202EF8);
                        }
                        func_80107D8C(0x14, 0x1A, 1, 0x7F);
                        D_8007335C = 1;
                        func_8022B588(&D_8007DC30);
                        func_8022B090();
                        if ((((Rec_func_8024C7BC_arg0 *) arg0)->m14) == 0x15) {
                            temp_f3 = *(f32 *)0x202F44;
                            sp18[0] = *(f32 *)0x202F40;
                            sp18[1] = temp_f3;
                            sp18[2] = temp_f3;
                        } else {
                            temp_f12 = *(f32 *)0x202F48;
                            func_8023A0DC(temp_f12, temp_f12, 0x41A00000, sp18, &D_80075598 + 4);
                        }
                        sp18[0] += (((Rec_func_8024C7BC_temp_s0 *) temp_s0)->m58);
                        sp18[1] += (((Rec_func_8024C7BC_temp_s0 *) temp_s0)->m5C);
                        D_800753E4 = 3;
                        sp18[2] += (((Rec_func_8024C7BC_temp_s0 *) temp_s0)->m60);
                        D_8002D2B4 = (s32) (((Rec_func_8024C7BC_temp_s0 *) temp_s0)->m71);
                        func_80263020(&D_800751C8, sp18, temp_s0 + 0x24);
                        (((Rec_func_8024C7BC_arg0 *) arg0)->m16) = 1;
                        D_8002DC60 = -0x1CC;
                        temp_v0 = (u16) (((Rec_func_8024C7BC_arg0 *) arg0)->m14) - 0xC;
                        if ((u32) temp_v0 < 0x13U) {
                            return *(s32 *)((temp_v0 * 4) + &jtbl_202F50);
                        }
                        func_80109DB4(4);
                        func_8023DF7C(0x80070000, &D_80075518, 0, 0xA, 0, 2);
                        D_80045C40 = 0;
                        (((Rec_func_8024C7BC_D_80075510 *) D_80075510)->m16) = 1;
                        D_8002D424 = 0;
                        return &D_8002D424;
                    }
                }
                /* Duplicate return node #38. Try simplifying control flow for better match */
                return var_v0;
            }
            temp_v1_3 = D_8002DC60 + M2C_FIELD(&D_80052770, s32 *, 4);
            D_8002DC60 = temp_v1_3;
            if (temp_v1_3 >= -0x1D) {
                D_800753E4 = 0;
                D_80030C74 = 1;
                D_8002D2B4 = (s32) D_800755D9;
                (((Rec_func_8024C7BC_D_80075510 *) D_80075510)->m16) = 2;
                func_8026E4CC(temp_s0, 0);
                if (D_8007335C != 0) {
                    D_8001FDF2 = 1;
                    D_8007335C = 0;
                }
                goto block_36;
            }
            var_v0 = (u8 *) (temp_v1_3 < -0x167);
            if (var_v0 == NULL) {
                var_v0 = &D_800753E4;
                if (D_8002D424 != 0) {
                    D_800753E4 = 0;
                    D_80030C74 = 1;
                    D_8002D424 = 0;
                    D_8002D2B4 = (s32) D_800755D9;
                    (((Rec_func_8024C7BC_D_80075510 *) D_80075510)->m16) = 2;
                    if (D_8007335C != 0) {
                        D_8001FDF2 = 1;
                        D_8007335C = 0;
                    }
                    func_8026E4CC(temp_s0, 0);
block_36:
                    func_8024C030(arg0);
                    temp_a0 = (((Rec_func_8024C7BC_arg0 *) arg0)->m14);
                    var_v0 = (u8 *)0x13;
                    if (temp_a0 != 0x13) {
                        func_8025F15C(temp_a0);
                        D_8002C1BC = 1;
                        var_v0 = &D_25EB34;
                        D_80052778 = &D_25EB34;
                    }
                }
            }
            /* Duplicate return node #38. Try simplifying control flow for better match */
            return var_v0;
        }
    }
    return var_v0;
}
