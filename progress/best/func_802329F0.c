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

s32 func_8023193C(f32 *);                           /* extern */
s32 func_80232908(void *);                          /* extern */
s32 func_802D0B28(s32, s32, M2C_UNK);               /* extern */
extern s32 D_8002D2B0;
extern s32 D_8002D2B4;
extern f32 D_8002D2BC;
extern s32 D_8005E9F0;
extern s32 D_8005EA14;
extern void *D_8005EA2C;

s32 func_802329F0(void *arg0_in, f32 arg1, u8 arg2) {
  void * arg0;
    f32 sp10[4];
    f32 temp_ft0;
    f32 temp_fv0;
    f32 temp_fv0f;
    f32 temp_fv1f;
    s32 temp_v0;
    s32 var_v0;
    s32 var_v0_entry;
  arg0 = arg0_in;

    if (!(arg2 & 1) || (temp_ft0 = arg1 * D_8002D2BC, temp_fv0f = M2C_FIELD(arg0, f32 *, 0) - M2C_FIELD(D_8005EA2C, f32 *, 0), temp_fv1f = M2C_FIELD(arg0, f32 *, 4) - M2C_FIELD(D_8005EA2C, f32 *, 4), temp_fv0 = M2C_FIELD(arg0, f32 *, 8) - M2C_FIELD(D_8005EA2C, f32 *, 8), var_v0_entry = 0, !((temp_ft0 * temp_ft0) < ((temp_fv0f * temp_fv0f) + (temp_fv1f * temp_fv1f) + (temp_fv0 * temp_fv0))))) {
        if (arg2 & 2) {
            sp10[0] = M2C_FIELD(arg0, f32 *, 0);
            { void *__fence_arg0; do { __fence_arg0 = arg0; } while (0); sp10[1] = M2C_FIELD(__fence_arg0, f32 *, 4); }
            sp10[2] = M2C_FIELD(arg0, f32 *, 8);
            sp10[3] = arg1;
            if (func_8023193C(sp10) & 1) {
                return 0;
            }
            if (((arg2 & 4) == 0) || (D_8005E9F0 == 0) || (D_8002D2B0 == 0) || ((var_v0 = 0, (func_802D0B28(D_8005EA14, D_8002D2B4, 0) != 0)) && (temp_v0 = func_80232908(arg0), var_v0 = 1, (*(s32 *)(D_8002D2B0 + (temp_v0 >> 3)) == 0)) && (var_v0 = 0, (((1 >> (temp_v0 & 7)) & 1) == 0)))) {
                var_v0 = 1;
            }
            /* Duplicate return node #13. Try simplifying control flow for better match */
            return var_v0;
        }
        if (((arg2 & 4) == 0) || (D_8005E9F0 == 0) || (D_8002D2B0 == 0) || ((var_v0 = 0, (func_802D0B28(D_8005EA14, D_8002D2B4, 0) != 0)) && (temp_v0 = func_80232908(arg0), var_v0 = 1, (*(s32 *)(D_8002D2B0 + (temp_v0 >> 3)) == 0)) && (var_v0 = 0, (((1 >> (temp_v0 & 7)) & 1) == 0)))) {
            var_v0 = 1;
        }
        /* Duplicate return node #13. Try simplifying control flow for better match */
        return var_v0;
    }
    return var_v0;
}
