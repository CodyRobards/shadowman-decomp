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

M2C_UNK func_80246F50(M2C_UNK, M2C_UNK);            /* extern */
extern M2C_UNK D_80030630;
extern M2C_UNK D_80074C48;

s32 func_802601F4(s32 arg0) {
    M2C_UNK *var_s0;
    u8 temp_v0;
    u8 temp_v0_2;
    u8 temp_v0_3;
    u8 temp_v1;

    var_s0 = &D_80030630;
loop_1:
    if ((M2C_FIELD(var_s0, s16 *, 0) == arg0) && (temp_v1 = M2C_FIELD(var_s0, u8 *, 3), ((temp_v1 & 0x38) != 0))) {
        if (temp_v1 & 0x10) {
            M2C_FIELD(var_s0, u8 *, 3) = (u8) (temp_v1 & 0xEF);
            func_80246F50(-1, 0);
        }
        if (M2C_FIELD(var_s0, u8 *, 3) & 0x20) {
            M2C_FIELD(var_s0, u8 *, 3) = (u8) (M2C_FIELD(var_s0, u8 *, 3) & 0xDF);
            func_80246F50(-1, 1);
        }
        if (arg0 != 0x14) {
            if (arg0 < 0x15) {
                if (arg0 != 1) {
                    goto block_18;
                }
                temp_v0 = M2C_FIELD(&D_80074C48, u8 *, 2) - 1;
                M2C_FIELD(&D_80074C48, u8 *, 2) = temp_v0;
                if ((temp_v0 << 0x18) > 0) {
                    M2C_FIELD(var_s0, u8 *, 3) = (u8) (M2C_FIELD(var_s0, u8 *, 3) | 8);
                }
            } else if (arg0 == 0x17) {
                temp_v0_2 = M2C_FIELD(&D_80074C48, u8 *, 1) - 1;
                M2C_FIELD(&D_80074C48, u8 *, 1) = temp_v0_2;
                if ((temp_v0_2 << 0x18) > 0) {
                    M2C_FIELD(var_s0, u8 *, 3) = (u8) (M2C_FIELD(var_s0, u8 *, 3) | 8);
                }
            } else {
block_18:
                M2C_FIELD(var_s0, u8 *, 3) = (u8) (M2C_FIELD(var_s0, u8 *, 3) & 0xF7);
                goto block_19;
            }
        } else {
            temp_v0_3 = M2C_FIELD(&D_80074C48, u8 *, 0) - 1;
            M2C_FIELD(&D_80074C48, u8 *, 0) = temp_v0_3;
            if ((temp_v0_3 << 0x18) > 0) {
                M2C_FIELD(var_s0, u8 *, 3) = (u8) (M2C_FIELD(var_s0, u8 *, 3) | 8);
            }
        }
    } else {
block_19:
        var_s0 += 8;
        if ((s32) var_s0 >= (s32) (&D_80030630 + 0x3C0)) {

        } else {
            goto loop_1;
        }
    }
    return 0;
}
