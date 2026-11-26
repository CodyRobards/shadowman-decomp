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

M2C_UNK func_8025EEF4(M2C_UNK);                     /* extern */
M2C_UNK func_8025EF64();               /* extern */
M2C_UNK func_802C0C1C(M2C_UNK, u8 *);               /* extern */
extern s32 D_8002D424;
extern M2C_UNK D_80030630;
extern u8 D_80074C34;
extern u8 D_80074C35;
extern u8 D_80074C36;
extern M2C_UNK D_80074C3A;

void func_8025E00C(void) {
    M2C_UNK var_a0;
    s16 temp_v1;
    s32 *var_v0;
    s32 temp_v1_2;

    if (D_8002D424 & 4) {
        if (D_80074C34 != 0) {
            D_80074C34 -= 1;
            D_80074C36 -= 1;
        } else {
            D_80074C34 = 4;
            D_80074C36 += 4;
        }
    } else if (D_8002D424 & 8) {
        if ((u8) D_80074C34 < 4U) {
            D_80074C34 += 1;
            D_80074C36 += 1;
        } else {
            D_80074C34 = 0;
            D_80074C36 -= 4;
        }
    }
    if (D_8002D424 & 1) {
        if (D_80074C35 != 0) {
            D_80074C35 -= 1;
            D_80074C36 -= 5;
        } else {
            D_80074C35 = 5;
            D_80074C36 += 0x19;
        }
    } else if (D_8002D424 & 2) {
        if ((u8) D_80074C35 < 5U) {
            D_80074C35 += 1;
            D_80074C36 += 5;
        } else {
            D_80074C35 = 0;
            D_80074C36 -= 0x19;
        }
    }
    if (D_8002D424 & 0x400) {
        temp_v1 = *(s16 *)((D_80074C36 << 5) + &D_80030630);
        if ((temp_v1 == 0) || (temp_v1 == 0x16) || (temp_v1 == 0x18) || (temp_v1 == 0x1D) || (temp_v1 == 4)) {
            func_8025EF64(0, &D_80074C35);
            var_v0 = (s32 *)0x80030000;
        } else if ((M2C_FIELD(&D_80074C3A, s8 *, 0) != -1) || (var_v0 = &D_8002D424, (M2C_FIELD(&D_80074C3A, s8 *, 1) != M2C_FIELD(&D_80074C3A, s8 *, 0)))) {
            func_802C0C1C(0, &D_80074C35);
            func_8025EEF4(0);
            func_8025EEF4(1);
            goto block_27;
        }
    } else {
block_27:
        var_v0 = &D_8002D424;
    }
    temp_v1_2 = *var_v0;
    var_a0 = 0;
    if ((temp_v1_2 & 0x100) || (var_a0 = 1, ((temp_v1_2 & 0x200) != 0))) {
        func_8025EF64(var_a0);
    }
}
