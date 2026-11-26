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

s8 func_802BA180();
extern char D_216B9C[];

void func_802BA1E4(void *arg0, s32 arg1, void *arg2) {
    s32 unksp12;
    s32 sp10;
    f32 var_fv0;
    s32 temp_a0;
    s32 temp_fv0f;
    void *temp_a1;

    temp_a1 = M2C_FIELD(arg2, s32 **, 8);
    if (temp_a1 != NULL) {
        if (M2C_FIELD(arg2, s16 *, 0x52) == 2) {
            temp_fv0f = (s32) M2C_FIELD(arg2, f32 *, 0x28);
            temp_a0 = temp_fv0f - 1;
            if (temp_a0 >= 0xA) {
                var_fv0 = 0.0f;
            } else if (temp_fv0f > 0) {
                var_fv0 = *(s32 *)((temp_a0 * 4) + D_216B9C);
            } else {
                goto block_6;
            }
        } else {
block_6:
            var_fv0 = M2C_FIELD(((M2C_FIELD(arg2, s32 *, 0x44) * 0x50) + M2C_FIELD(temp_a1, s32 *, 8)), f32 *, 0x10);
        }
        sp10 = (s32) var_fv0;
        M2C_FIELD(arg0, u16 *, 0x1C) += unksp12;
        M2C_FIELD(arg0, u8 *, 0x55) = (u8) M2C_FIELD(arg2, u8 *, 0x53);
        M2C_FIELD(arg0, s8 *, 0x56) = func_802BA180(M2C_FIELD(arg2, s16 *, 0x52), temp_a1);
    }
}
