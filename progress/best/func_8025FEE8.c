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

extern M2C_UNK D_80030630;
extern M2C_UNK D_80074C48;

s32 func_8025FEE8(u32 arg0) {
    M2C_UNK *var_v1;
    u32 var_a0;

    var_a0 = arg0;
    if (var_a0 == 0x19) {
        var_a0 = 7;
    }
    if (var_a0 != 0x14) {
        if (var_a0 < 0x15U) {
            if (var_a0 != 1) {

            } else {
                M2C_FIELD(&D_80074C48, u8 *, 2) = (u8) (M2C_FIELD(&D_80074C48, u8 *, 2) + 1);
            }
        } else if (var_a0 == 0x17) {
            M2C_FIELD(&D_80074C48, u8 *, 1) = (u8) (M2C_FIELD(&D_80074C48, u8 *, 1) + 1);
        }
    } else {
        M2C_FIELD(&D_80074C48, u8 *, 0) = (u8) (M2C_FIELD(&D_80074C48, u8 *, 0) + 1);
    }
    var_v1 = &D_80030630;
loop_13:
    if (M2C_FIELD(var_v1, s16 *, 0) != var_a0) {
        var_v1 += 0x20;
        if ((s32) var_v1 >= (s32) (&D_80030630 + 0x3C0)) {
            return 0;
        }
        goto loop_13;
    }
    if ((var_a0 == 0x1A) && (M2C_FIELD(var_v1, u8 *, 3) & 0x38)) {
        var_v1 = &D_80030630 + 0x260;
    }
    if (var_a0 == 0x1E) {
        if (M2C_FIELD(var_v1, u8 *, 3) & 0x38) {
            var_v1 = &D_80030630 + 0x2E0;
            goto block_22;
        }
        goto block_23;
    }
block_22:
    if (!(M2C_FIELD(var_v1, u8 *, 3) & 0x38)) {
block_23:
        M2C_FIELD(var_v1, u8 *, 3) = (u8) (M2C_FIELD(var_v1, u8 *, 3) | 8);
    }
    return 1;
}
