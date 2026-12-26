/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64 -fno-expensive-optimizations, tried by autopilot */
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

f32 func_8022EBE8(f32); /* matched callee */
void func_802A6448(void *); /* matched callee */
void func_802A6808(void *); /* matched callee */
void func_802A7E94(); /* matched callee */
extern M2C_UNK D_80036B1C;
extern void *D_8005EA2C;
extern M2C_UNK D_8007DB88;

/* Warning: Gap in callee-saved word stack region.
 * Saved: [0x20, 0x24, 0x28, 0x38, 0x3c, 0x40, 0x44], gap at: 0x2c. */
void func_802B4E28(void *arg0) {
    f32 temp_f0;
    f32 temp_f20;
    f32 temp_f21;
    f32 temp_f22;
    f32 temp_f22_2;
    f32 temp_f2;
    f32 temp_f5;
    s32 var_a3;
    void *temp_v0;

    func_802A6808(arg0);
    temp_f20 = *(f32 *)0x216AB8;
    temp_v0 = *(void **)0x217C14;
    temp_f22 = M2C_FIELD(temp_v0, f32 *, 0x10);
    temp_f21 = M2C_FIELD(temp_v0, f32 *, 8);
    M2C_FIELD(D_8005EA2C, f32 *, 0) = (f32) (M2C_FIELD(D_8005EA2C, f32 *, 0) + func_8022EBE8(temp_f20));
    M2C_FIELD(D_8005EA2C, f32 *, 4) = (f32) (M2C_FIELD(D_8005EA2C, f32 *, 4) + func_8022EBE8(temp_f20));
    M2C_FIELD(D_8005EA2C, f32 *, 8) = (f32) (M2C_FIELD(D_8005EA2C, f32 *, 8) + func_8022EBE8(temp_f20));
    temp_f5 = M2C_FIELD(arg0, f32 *, 0x2C);
    temp_f2 = *(f32 *)0x216ABC;
    temp_f22_2 = temp_f22 / temp_f5;
    if (!(temp_f2 <= temp_f22_2)) {
        var_a3 = (s32) temp_f22_2;
    } else {
        var_a3 = (s32) (temp_f22_2 - temp_f2) | 0x80000000;
    }
    func_802A7E94((s32) (arg0 + 0x54), (s32) &D_80036B1C, temp_f21 - ((M2C_FIELD(arg0, f32 *, 0x30) / temp_f5) * temp_f21), var_a3, 1U, 0x21, /* extra? */ 0);
    temp_f0 = M2C_FIELD(arg0, f32 *, 0x30) - M2C_FIELD(&D_8007DB88, f32 *, 4);
    M2C_FIELD(arg0, f32 *, 0x30) = temp_f0;
    if (temp_f0 <= 0.0f) {
        M2C_FIELD(arg0, f32 *, 0x30) = 0.0f;
    }
    if (M2C_FIELD(arg0, f32 *, 0x30) <= 0.0f) {
        func_802A6448(arg0);
    }
}
