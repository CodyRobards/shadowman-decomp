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

M2C_UNK func_80104980(M2C_UNK, s32, M2C_UNK *, M2C_UNK *); /* extern */
M2C_UNK func_80109A1C(s32);                         /* extern */
M2C_UNK func_80109D88();                            /* extern */
M2C_UNK func_80225570();                            /* extern */
M2C_UNK func_8022B090();                            /* extern */
M2C_UNK func_8022B588(M2C_UNK *);                   /* extern */
s32 func_8022EFF4(M2C_UNK *, M2C_UNK, s32);         /* extern */
M2C_UNK func_8025F12C(M2C_UNK, s8);                 /* extern */
M2C_UNK func_8025FDC4();                            /* extern */
s32 func_8025FEA0(M2C_UNK);                         /* extern */
M2C_UNK func_8025FEE8(M2C_UNK);                     /* extern */
M2C_UNK func_802601F4(M2C_UNK);                     /* extern */
M2C_UNK func_80266BA4(s32, M2C_UNK, M2C_UNK *);     /* extern */
s8 func_80268AF8(M2C_UNK);                          /* extern */
s32 func_8026E2F4(M2C_UNK);                         /* extern */
extern M2C_UNK D_109620;
extern u8 D_209890[];
extern M2C_UNK D_25DF9C;
extern s32 D_8002C11C;
extern s8 D_8002C1BC;
extern M2C_UNK D_8002DBD0;
extern s32 D_8002E0A0;
extern M2C_UNK D_80030630;
extern s8 D_80030BD0;
extern M2C_UNK D_80036B10;
extern M2C_UNK D_8004AE08;
extern M2C_UNK D_8004AE18;
extern s8 D_8004DF42;
extern M2C_UNK *D_80052778;
extern s32 D_80074BB0;
extern s32 D_80074C20;
extern u8 D_80074C32;
extern s8 D_80074C33;
extern M2C_UNK D_80074C3A;
extern s32 D_80074C40;
extern M2C_UNK D_80074C48;
extern M2C_UNK D_80075500;
extern M2C_UNK D_80075508;
extern s32 D_80075F4C;
extern M2C_UNK D_8007DC30;

void func_8025EB34(void) {
  void *D_8002DBD0_arg;
    M2C_UNK *var_a0;
    s32 temp_v1_2;
    s32 var_a1;
    u8 temp_v1;
u8 __repair_result_temp_v1;
    

    D_80074C40 = 0;
    func_80266BA4(D_8002E0A0, 0x10, &D_109620);
    func_80109D88();
    D_8004DF42 = 0;
    func_8022B588(&D_8007DC30);
    func_8022B090();
    if (D_80075F4C != 0) {
        u8 *p;
        p = (u8 *)&D_80030630;
        p[0x63] = p[0x63] | 8;
    } else {
        u8 *p;
        p = (u8 *)&D_80030630;
        p[0x63] = p[0x63] & 0xF7;
    }
    if (M2C_FIELD(&D_80036B10, s32 *, 0) != 0) {
        func_80109A1C(M2C_FIELD(&D_80036B10, s32 *, 0));
        M2C_FIELD(&D_80036B10, s32 *, 0) = 0;
    }
    if (M2C_FIELD(&D_80036B10, s32 *, 4) != 0) {
        func_80109A1C(M2C_FIELD(&D_80036B10, s32 *, 4));
        M2C_FIELD(&D_80036B10, s32 *, 4) = 0;
    }
    if (M2C_FIELD(&D_80075508, s32 *, 0) != 0) {
        func_80109A1C(M2C_FIELD(&D_80075508, s32 *, 0));
        M2C_FIELD(&D_80075508, s32 *, 0) = 0;
    }
    if (M2C_FIELD(&D_80075508, s32 *, 4) != 0) {
        func_80109A1C(M2C_FIELD(&D_80075508, s32 *, 4));
        M2C_FIELD(&D_80075508, s32 *, 4) = 0;
    }
    if (M2C_FIELD(&D_80075500, s32 *, 0) != 0) {
        func_80109A1C(M2C_FIELD(&D_80075500, s32 *, 0));
        M2C_FIELD(&D_80075500, s32 *, 0) = 0;
    }
    if (M2C_FIELD(&D_80075500, s32 *, 4) != 0) {
        func_80109A1C(M2C_FIELD(&D_80075500, s32 *, 4));
        M2C_FIELD(&D_80075500, s32 *, 4) = 0;
    }
    if (func_8026E2F4(0x20) != 0) {
        D_80030BD0 = 1;
    } else {
        D_80030BD0 = 0;
    }
    D_8002C1BC = 1;
    D_80052778 = &D_25DF9C;
    func_80225570();
    D_80074C20 = func_8022EFF4(&D_8004AE08, 1, D_8002C11C + 0x12E00);
    func_80104980(0x4B, D_8002C11C, &D_8004AE08, &D_8004AE18);
    func_8025FDC4();
    if (((struct { u8 pad[8]; s16 value; u8 rest[0x2A]; } *)D_209890)[D_80074BB0].value == 0) {
        D_80074C32 = 1;
    } else {
        D_80074C32 = 2;
    }
    if ((u32) (D_80074BB0 - 4) >= 0xCU) {
        D_80074C32 |= 4;
    }
    if (func_80268AF8(8) != 0) {
        func_8025FEE8(5);
    } else if (func_8025FEA0(5) & 0xFF) {
        func_802601F4(5);
    }
    func_8025F12C(5, func_80268AF8(8));
    func_8025F12C(0x1E, func_80268AF8(7));
    func_8025F12C(0x1A, func_80268AF8(6));
    func_8025F12C(0xC, func_80268AF8(9));
    func_8025F12C(0xD, func_80268AF8(9));
    func_8025F12C(0x17, M2C_FIELD(&D_80074C48, s8 *, 1));
    func_8025F12C(0x14, M2C_FIELD(&D_80074C48, s8 *, 0));
    func_8025F12C(1, M2C_FIELD(&D_80074C48, s8 *, 2));
    /*__repair_loop_weight*/do {  var_a1 = 0;  } while (0);
    { var_a0 = &D_80030630; }
    M2C_FIELD(&D_80074C3A, s8 *, 1) = -1;
    M2C_FIELD(&D_80074C3A, s8 *, 0) = -1;
    D_8002DBD0_arg = &D_8002DBD0;
    D_80074C33 = 0;
    loop_0: {
        do { __repair_result_temp_v1 = M2C_FIELD(var_a0, u8 *, 3); } while (0);
        if (__repair_result_temp_v1 & 0x30) {
            do { M2C_FIELD(var_a0, u8 *, 3) = (u8) ((__repair_result_temp_v1 & 0xCF) | 8); } while (0);
        }
        loop_goto_1:
        {
 temp_v1_2 = M2C_FIELD(var_a0, s16 *, 0);
        }
        if (0)
        {
            goto loop_goto_1;
        }
        if ((temp_v1_2 == M2C_FIELD(D_8002DBD0_arg, s32 *, 4)) && (M2C_FIELD(&D_80074C3A, s8 *, 0) == -1)) {
            M2C_FIELD(&D_80074C3A, s8 *, 0) = var_a1;
            temp_v1 = (M2C_FIELD(var_a0, u8 *, 3) & 0xF7) | 0x10;
            goto block_36;
        }
        if ((temp_v1_2 == M2C_FIELD(D_8002DBD0_arg, s32 *, 0x14)) && (M2C_FIELD(&D_80074C3A, s8 *, 1) == -1)) {
            M2C_FIELD(&D_80074C3A, s8 *, 1) = var_a1;
            temp_v1 = (M2C_FIELD(var_a0, u8 *, 3) & 0xF7) | 0x20;
block_36:
            M2C_FIELD(var_a0, u8 *, 3) = temp_v1;
        do { do { var_a1 += 1; } while (0); } while (0); } else { do { do { var_a1 += 1; } while (0); } while (0); }
        do { do { do { var_a0 += 8; } while (0); } while (0); } while (0);
    } if (var_a1 < 0x1E) { goto loop_0; }
}
