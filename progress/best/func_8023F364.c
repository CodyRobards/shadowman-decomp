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

f32 func_8023F2B0(f32, f32);                        /* extern */

/* Warning: Gap in callee-saved word stack region.
 * Saved: [0x10, 0x14, 0x20, 0x24, 0x38, 0x3c, 0x48, 0x4c, 0x58, 0x5c, 0x68, 0x6c, 0x70, 0x74], gap at: 0x18. */
typedef struct { f32 __repair_v[3]; } __repair_vec3;
void func_8023F364(void *arg0, void *arg1, void *arg2, f32 arg3) {
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f20;
    f32 temp_f21;
    f32 temp_f27;
    f32 temp_f28;
    f32 temp_f29;
    f32 temp_f30;
    f32 temp_f31;
    f32 var_f20;
    f32 var_f22;
    f32 var_f23;
    f32 var_f24;
    f32 var_f25;
    f32 var_f26;
    f32 var_f5;

    var_f20 = arg3;
    if (var_f20 <= 0.0f) {
        (*(__repair_vec3 *) ((s8 *) (arg2) + 0)) = (*(__repair_vec3 *) ((s8 *) (arg0) + 0));
        M2C_FIELD(arg2, f32 *, 0xC) = (f32) M2C_FIELD(arg0, f32 *, 0xC);
        return;
    }
    temp_f27 = *(f32 *)0x2026A0;
    if (temp_f27 <= var_f20) {
        (*(__repair_vec3 *) ((s8 *) (arg2) + 0)) = (*(__repair_vec3 *) ((s8 *) (arg1) + 0));
        M2C_FIELD(arg2, f32 *, 0xC) = (f32) M2C_FIELD(arg1, f32 *, 0xC);
        return;
    }
    var_f26 = M2C_FIELD(arg1, f32 *, 0);
    temp_f31 = M2C_FIELD(arg0, f32 *, 0);
    var_f25 = M2C_FIELD(arg1, f32 *, 4);
    temp_f30 = M2C_FIELD(arg0, f32 *, 4);
    var_f24 = M2C_FIELD(arg1, f32 *, 8);
    temp_f29 = M2C_FIELD(arg0, f32 *, 8);
    var_f23 = M2C_FIELD(arg1, f32 *, 0xC);
    temp_f28 = M2C_FIELD(arg0, f32 *, 0xC);
    var_f22 = (temp_f31 * var_f26) + (temp_f30 * var_f25) + (temp_f29 * var_f24) + (temp_f28 * var_f23);
    if (var_f22 < 0.0f) {
        var_f22 = -var_f22;
        var_f26 = -var_f26;
        var_f25 = -var_f25;
        var_f24 = -var_f24;
        var_f23 = -var_f23;
    }
    temp_f21 = temp_f27 - (var_f22 * var_f22);
    if (*(f32 *)0x2026A4 < temp_f21) {
        temp_f20 = func_8023F2B0(temp_f21, var_f20);
        temp_f0 = func_8023F2B0(temp_f21, temp_f27 - var_f20);
        temp_f0_2 = temp_f27 / sqrtf((temp_f0 * temp_f0) + (temp_f20 * temp_f20) + (2.0f * temp_f0 * temp_f20 * var_f22));
        var_f5 = temp_f0 * temp_f0_2;
        var_f20 = temp_f20 * temp_f0_2;
    } else {
        var_f5 = temp_f27 - var_f20;
    }
    do { do { M2C_FIELD(arg2, f32 *, 0) = (f32) ((temp_f31 * var_f5) + (var_f26 * var_f20));
    M2C_FIELD(arg2, f32 *, 4) = (f32) ((temp_f30 * var_f5) + (var_f25 * var_f20));
    M2C_FIELD(arg2, f32 *, 8) = (f32) ((temp_f29 * var_f5) + (var_f24 * var_f20));
    M2C_FIELD(arg2, f32 *, 0xC) = (f32) ((temp_f28 * var_f5) + (var_f23 * var_f20)); } while (0); } while (0);
}
