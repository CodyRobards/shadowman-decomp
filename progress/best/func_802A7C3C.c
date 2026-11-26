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

s32 func_80268E6C(M2C_UNK, M2C_UNK);                /* extern */
extern M2C_UNK D_8002DBD0;
extern u8 D_8007DB78[];

s32 func_802A7C3C(void) {
    s32 var_s0;

    var_s0 = 0;
    if (M2C_FIELD(&D_8002DBD0, s32 *, 4) != 0xA) {
        if (M2C_FIELD(&D_8002DBD0, s32 *, 0x14) == 0xA) {
            var_s0 = 1;
            goto block_3;
        }
        /* Duplicate return node #7. Try simplifying control flow for better match */
        return 0;
    }
block_3:
    if (M2C_FIELD((var_s0 + D_8007DB78), u8 *, 0x48) == 1) {
        if (func_80268E6C(5, -0x64) != 0) {
            M2C_FIELD(((var_s0 * 0x10) + D_8007DB78), f32 *, 0x78) = *(f32 *)(f32 *)0x216308;
            return 1;
        }
        /* Duplicate return node #7. Try simplifying control flow for better match */
        return 0;
    }
    return 0;
}
