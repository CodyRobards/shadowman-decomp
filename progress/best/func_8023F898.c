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

void func_8023F898(void *arg0, void *arg1) {
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f11;
    f32 temp_f11_2;
    f32 temp_f11_3;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f3_3;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 temp_f6;
    f32 temp_f7;
    f32 temp_f7_2;
    f32 temp_f8;
    f32 temp_f8_2;
    f32 var_f7;

    temp_f7 = M2C_FIELD(arg0, f32 *, 0);
    temp_f11 = temp_f7 * temp_f7;
    temp_f6 = M2C_FIELD(arg0, f32 *, 4);
    temp_f4 = temp_f6 * temp_f6;
    temp_f3 = M2C_FIELD(arg0, f32 *, 8);
    temp_f2 = temp_f3 * temp_f3;
    temp_f0 = temp_f11 + temp_f4 + temp_f2;
    if (temp_f2 == temp_f0) {
        if (!(temp_f3 < 0.0f)) {
            M2C_FIELD(arg1, f32 *, 4) = 0.0f;
            M2C_FIELD(arg1, f32 *, 8) = 0.0f;
            M2C_FIELD(arg1, f32 *, 0xC) = 0.0f;
            M2C_FIELD(arg1, f32 *, 0) = *(f32 *)(f32 *)0x2026BC;
            return;
        }
        M2C_FIELD(arg1, f32 *, 0) = 0.0f;
        M2C_FIELD(arg1, f32 *, 4) = 0.0f;
        M2C_FIELD(arg1, f32 *, 0xC) = 0.0f;
        M2C_FIELD(arg1, f32 *, 8) = *(f32 *)(f32 *)0x2026B8;
        return;
    }
    if (temp_f4 == temp_f0) {
        temp_f8_2 = *(f32 *)0x2026C0;
        var_f7 = temp_f8_2;
        if (!(temp_f6 < 0.0f)) {
            var_f7 = -var_f7;
        }
        M2C_FIELD(arg1, f32 *, 0) = temp_f8_2;
        M2C_FIELD(arg1, f32 *, 4) = var_f7;
        M2C_FIELD(arg1, f32 *, 8) = 0.0f;
        M2C_FIELD(arg1, f32 *, 0xC) = 0.0f;
    } else {
        temp_f0_2 = sqrtf(temp_f0);
        temp_f4_2 = temp_f0_2 + temp_f3;
        temp_f3_2 = temp_f7 * temp_f6;
        temp_f11_2 = temp_f11 + temp_f2;
        temp_f2_2 = (sqrtf(temp_f11_2) * temp_f4_2) + (temp_f3 * temp_f0_2) + temp_f11_2;
        temp_f3_3 = temp_f3_2 * temp_f4_2;
        temp_f8 = temp_f4_2 * temp_f2_2;
        temp_f7_2 = (-temp_f6 * temp_f2_2) + (temp_f3_2 * temp_f7);
        temp_f2_3 = (temp_f7 * temp_f2_2) + (temp_f3_2 * temp_f6);
        temp_f11_3 = *(f32 *)0x2026C4 / (f32) sqrt((f64) ((temp_f8 * temp_f8) + (temp_f7_2 * temp_f7_2) + (temp_f2_3 * temp_f2_3) + (temp_f3_3 * temp_f3_3)));
        M2C_FIELD(arg1, f32 *, 0) = (f32) (temp_f8 * temp_f11_3);
        M2C_FIELD(arg1, f32 *, 4) = (f32) (temp_f7_2 * temp_f11_3);
        M2C_FIELD(arg1, f32 *, 8) = (f32) (temp_f2_3 * temp_f11_3);
        M2C_FIELD(arg1, f32 *, 0xC) = (f32) (temp_f3_3 * temp_f11_3);
    }
}
