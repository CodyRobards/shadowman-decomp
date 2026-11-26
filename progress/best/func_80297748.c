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

f64 func_8011BDB0(f64);                             /* extern */
f32 func_8022EC3C(f32);                             /* extern */
extern s32 D_8005276C;
extern M2C_UNK D_8007DB78;

void func_80297748(void *arg0, f32 arg1) {
    f32 temp_f22;
    f32 temp_f24;
    f64 temp_f20;
    f64 temp_f20_2;
    f64 temp_f22_2;
    f64 temp_f24_2;

    temp_f24 = (f32) D_8005276C;
    temp_f22 = func_8022EC3C(*(f32 *)0x215904) + *(f32 *)0x215910;
    temp_f24_2 = (f64) M2C_FIELD(arg0, f32 *, 0);
    temp_f20 = (f64) ((arg1 * *(f32 *)0x215908) + (temp_f24 * *(f32 *)0x21590C));
    temp_f22_2 = (f64) temp_f22;
    temp_f20_2 = (f64) M2C_FIELD(arg0, f32 *, 8);
    M2C_FIELD(arg0, f32 *, 0) = (f32) (temp_f24_2 + (func_8011BDB0(temp_f20) * temp_f22_2 * (f64) M2C_FIELD(&D_8007DB78, f32 *, 0x14)));
    M2C_FIELD(arg0, f32 *, 8) = (f32) (temp_f20_2 + (func_8011BDB0(temp_f20) * temp_f22_2 * (f64) M2C_FIELD(&D_8007DB78, f32 *, 0x14)));
}
