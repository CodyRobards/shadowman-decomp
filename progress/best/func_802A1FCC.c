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

M2C_UNK func_8023E724(s32, s32, M2C_UNK *, void *); /* extern */
void *func_80296BC0(M2C_UNK *, M2C_UNK, M2C_UNK *); /* extern */
extern M2C_UNK D_80036B1C;
extern M2C_UNK D_80036D68;

void *func_802A1FCC(f32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    f64 var_f2;
    void *temp_v0;
    void *var_v0;

    var_v0 = NULL;
    if (arg1 != 0) {
        temp_v0 = func_80296BC0(&D_80036B1C, 0, &D_80036D68);
        var_v0 = temp_v0;
        if (temp_v0 != NULL) {
            var_f2 = (f64) arg3;
            M2C_FIELD(temp_v0, s32 *, 0x6C) = arg2;
            M2C_FIELD(temp_v0, f32 *, 0x50) = arg0;
            M2C_FIELD(temp_v0, f32 *, 0x54) = arg0;
            M2C_FIELD(temp_v0, s32 *, 0x44) = arg1;
            if (arg3 < 0) {
                var_f2 += *(f64 *)0x215FC0;
            }
            M2C_FIELD(temp_v0, f32 *, 0xC) = (f32) var_f2;
            func_8023E724(arg1, arg2, &D_80036B1C, temp_v0);
            var_v0 = temp_v0;
        }
    }
    return var_v0;
}
