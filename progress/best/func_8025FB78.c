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

M2C_UNK func_80104980(M2C_UNK, s32, M2C_UNK *, M2C_UNK *); /* extern */
u32 func_80104BC0(M2C_UNK *, M2C_UNK);              /* extern */
M2C_UNK func_80225570();                            /* extern */
M2C_UNK func_8022B090();                            /* extern */
M2C_UNK func_8022B588(M2C_UNK *);                   /* extern */
s32 func_8022EFF4(M2C_UNK *, M2C_UNK, s32);         /* extern */
s32 func_8026E2F4(s16);                             /* extern */
extern M2C_UNK D_25F1E8;
extern s32 D_8002C11C;
extern s8 D_8002C1BC;
extern M2C_UNK D_800309F0;
extern M2C_UNK D_8004AE08;
extern M2C_UNK D_8004AE18;
extern M2C_UNK *D_80052778;
extern M2C_UNK D_80074BB0;
extern s32 D_80074C24;
extern s32 D_80074C28;
extern u32 D_80074C2C;
extern s8 D_80074C30;
extern s8 D_80074C31;
extern s8 D_80074C37;
extern s8 D_80074C38;
extern u8 D_80074C39;
extern M2C_UNK D_8007DB78;
extern M2C_UNK D_8007DC30;

void func_8025FB78(void) {
    M2C_UNK *var_s0;
    M2C_UNK *var_v1;
    s32 temp_a1;
    u32 var_s4;
    u8 var_s4_2;

    func_8022B090();
    func_8022B588(&D_8007DC30);
    D_8002C1BC = 1;
    D_80052778 = &D_25F1E8;
    func_80225570();
    var_s4 = 0;
    D_80074C24 = func_8022EFF4(&D_8004AE08, 5, D_8002C11C + 0x12E00);
    D_80074C30 = 0;
    D_80074C31 = 0;
    D_80074C2C = func_80104BC0(&D_8004AE08, 0x4D);
    temp_a1 = D_80074C24 + ((func_80104BC0(&D_8004AE08, 5) >> 2) * 4);
    D_80074C28 = temp_a1;
    func_80104980(0x4D, temp_a1, &D_8004AE08, &D_8004AE18);
    func_80104980(0x4C, D_8002C11C, &D_8004AE08, &D_8004AE18);
    var_s0 = &D_800309F0;
    do {
        if (func_8026E2F4(M2C_FIELD(var_s0, s16 *, 0)) == 0) {
            if (M2C_FIELD(&D_8007DB78, u8 *, 0x8D) != 0) {
                M2C_FIELD(var_s0, s8 *, 2) = 0;
            } else {
                goto block_5;
            }
        } else {
block_5:
            M2C_FIELD(var_s0, s8 *, 2) = 1;
        }
        var_s4 += 1;
        var_s0 += 7;
    } while (var_s4 < 0x11U);
    if (M2C_FIELD(&D_80074BB0, s32 *, 0) != 0x15) {
        D_80074C39 = M2C_FIELD(&D_80074BB0, u8 *, 3);
        if ((u32) (M2C_FIELD(&D_80074BB0, u8 *, 3) & 0xFF) >= 0x10U) {
            D_80074C39 = M2C_FIELD(&D_80074BB0, u8 *, 3) - 0x10;
        }
    } else {
        D_80074C39 = 0;
    }
    var_s4_2 = 0;
    var_v1 = &D_800309F0;
loop_12:
    if (M2C_FIELD(var_v1, u8 *, 3) == D_80074C39) {
        D_80074C39 = var_s4_2;
    } else {
        var_s4_2 += 1;
        var_v1 += 0x1C;
        if (var_s4_2 < 0x11U) {
            goto loop_12;
        }
    }
    D_80074C37 = D_80074C39 & 3;
    D_80074C38 = (s8) ((u8) D_80074C39 >> 2);
}
