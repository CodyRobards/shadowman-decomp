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

M2C_UNK func_802A1FCC(f32, s32, s32, M2C_UNK);      /* extern */
M2C_UNK func_802A6508(void *, M2C_UNK);             /* extern */
M2C_UNK func_802A6588(void *, void *);              /* extern */
M2C_UNK func_802A8F34(void *);                      /* extern */
M2C_UNK func_802BA1E4(s32, void *, void *);         /* extern */
extern s32 D_8007BD38;
extern s32 D_8007BD3C;

void func_802A8E64(void *arg0, s32 arg1, void *arg2) {
    M2C_UNK var_a1;
    void *temp_a1;

    if (arg1 == 1) {
        temp_a1 = M2C_FIELD(arg2, M2C_UNK **, 8);
        func_802BA1E4(M2C_FIELD(temp_a1, s32 *, 0x6C), temp_a1, arg0);
        func_802A1FCC(*(f32 *)0x2163C8, D_8007BD38, D_8007BD3C, 1);
        func_802A8F34(arg0);
        var_a1 = 0xA;
        goto block_4;
    }
    if (arg1 == 2) {
        func_802A6588(arg0, arg2);
        var_a1 = 9;
block_4:
        func_802A6508(arg0, var_a1);
        M2C_FIELD(arg0, s32 *, 0x30) = 0;
        return;
    }
    if (!(M2C_FIELD(arg0, u8 *, 0x50) & 4)) {
        M2C_FIELD(arg0, u8 *, 0x51) = (u8) (M2C_FIELD(arg0, u8 *, 0x51) + 1);
        M2C_FIELD(arg0, u8 *, 0x50) = (u8) (M2C_FIELD(arg0, u8 *, 0x50) | 4);
        func_802A8F34(arg0);
        func_802A6508(arg0, 9);
    }
}
