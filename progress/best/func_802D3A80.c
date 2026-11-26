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

s32 func_8025FEA0();          /* extern */
M2C_UNK func_8026E26C(s32);                         /* extern */
s32 func_8026E2F4(s32);                             /* extern */
M2C_UNK func_802D2B40(s32);                         /* extern */
extern M2C_UNK D_21A094;
extern s32 D_80045BBC;
extern s32 D_80074BB0;
extern M2C_UNK D_80075568;
extern s8 D_80075F21;
extern M2C_UNK D_8007C330;
extern s32 D_8007C33C;
extern u8 D_8007DC04;
extern u8 D_8007DC05;

void func_802D3A80(void) {
    s32 temp_s0;
    s32 temp_s1;
    s32 temp_s1_2;
    s32 var_a0;
    void *temp_a0;

    if ((u32) (D_8007DC04 - 4) >= 2U) {
        M2C_FIELD(&D_8007C330, s32 *, 0) = (s32) M2C_FIELD(&D_80075568, s32 *, 0x24);
        M2C_FIELD(&D_8007C330, s32 *, 4) = (s32) M2C_FIELD(&D_80075568, s32 *, 0x28);
        M2C_FIELD(&D_8007C330, s32 *, 8) = (s32) M2C_FIELD(&D_80075568, s32 *, 0x2C);
        temp_s1 = func_8025FEA0(0x10, M2C_FIELD(&D_80075568, s32 *, 0x24), M2C_FIELD(&D_80075568, s32 *, 0x28), M2C_FIELD(&D_80075568, s32 *, 0x2C));
        temp_s0 = func_8025FEA0(0x11);
        temp_s1_2 = (temp_s1 & 0xFF) + (temp_s0 & 0xFF) + (func_8025FEA0(0x1C) & 0xFF);
        if ((D_80074BB0 == 0x10) && (temp_s1_2 == 3) && (func_8026E2F4(0x20) == 0)) {
            var_a0 = 7;
            if (func_8026E2F4(0xE) != 0) {
                var_a0 = 6;
            }
            func_802D2B40(var_a0);
            func_8026E26C(0xF);
            D_80045BBC = 1;
            return;
        }
        if ((D_8007DC05 != 0) || (D_80075F21 != -1)) {
            temp_a0 = (D_80074BB0 * 8) + &D_21A094;
            if ((M2C_FIELD(temp_a0, s32 *, 0) != -1) && (func_8026E2F4(M2C_FIELD(temp_a0, s32 *, 4)) == 0)) {
                func_8026E26C(M2C_FIELD(((D_80074BB0 * 8) + &D_21A094), s32 *, 4));
                func_802D2B40(*(s32 *)((D_80074BB0 * 8) + &D_21A094));
                if (D_8007C33C == 1) {
                    goto block_12;
                }
            } else {
                goto block_13;
            }
        }
    } else {
block_12:
block_13:
        func_802D2B40((s32) D_80075F21);
    }
}
