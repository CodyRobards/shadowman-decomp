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

extern float D_8007DB8C;
extern float D_8002D200;
extern float D_8002D204;
f32 func_801132A0(f32);                             /* extern */
f32 func_80113BE0(f32);                             /* extern */
s32 func_8021F8CC(f32, f32, u32, u32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32); /* extern */
f32 func_8022EBE8(f32);                             /* extern */
f32 func_8022EC3C(f32);                             /* extern */
void *func_80296738();
extern void *D_8002C1B0;
extern s32 D_8005276C;
extern char D_8007DB88[];

/* Warning: Gap in callee-saved word stack region.
 * Saved: [0x40, 0x44, 0x48, 0x4c, 0x50, 0x54, 0x68, 0x6c, 0x70, 0x74], gap at: 0x58. */
void func_8029FE00(void *arg0) {
    void *p8002C1B0_2;
    void *p8002C1B0;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f20;
    f32 temp_f20_2;
    f32 temp_f20_3;
    f32 temp_f21;
    f32 temp_f21_2;
    f32 temp_f22;
    f32 temp_f23;
    f32 temp_f24;
    f32 temp_f5;
    f32 temp_f5_2;
    f32 temp_f5_3;
    f32 var_f0;
    f32 var_f0_2;
    f32 var_f0_3;
    f32 var_f5;
    s32 *var_s0;
    u8 var_s1;
    u32 temp_a0_2;
    u32 temp_a1_2;
    u8 temp_a0;
    u8 temp_a1;
    void *temp_v0;
    int temp;

    temp_f20 = *(f32 *)0x215E3C;
    M2C_FIELD(arg0, f32 *, 0) = (f32) (M2C_FIELD(arg0, f32 *, 0xC) + func_8022EBE8(temp_f20));
    M2C_FIELD(arg0, f32 *, 4) = (f32) (M2C_FIELD(arg0, f32 *, 0x10) + func_8022EBE8(temp_f20));
    temp_f0 = M2C_FIELD(arg0, f32 *, 0x54) - D_8007DB8C;
    M2C_FIELD(arg0, f32 *, 0x54) = temp_f0;
    if (temp_f0 <= 0.0f) {
        M2C_FIELD(arg0, f32 *, 0x54) = 0.0f;
    }
    temp_v0 = func_80296738(M2C_FIELD(arg0, s32 *, 0x6C));
    D_8002C1B0 = temp_v0;
    if (temp_v0 != NULL) {
        temp_f5 = M2C_FIELD(arg0, f32 *, 0x54);
        temp_f0_2 = *(f32 *)0x215E40;
        if (temp_f0_2 < temp_f5) {
            var_f0 = *(f32 *)0x215E48 - ((temp_f5 - temp_f0_2) * *(f32 *)0x215E44);
            temp_f5_2 = *(f32 *)0x215E4C;
            if (temp_f5_2 <= var_f0) {
                var_f0_2 = var_f0 - temp_f5_2;
                goto block_10;
            }
            goto block_9;
        }
        var_f0 = temp_f5 * *(f32 *)0x215E50;
        temp_f5_3 = *(f32 *)0x215E54;
        if (temp_f5_3 > var_f0) {
block_9:
            var_s1 = (s32) var_f0;
            var_s0 = (s32 *)0x80050000;
        } else {
            var_f0_2 = var_f0 - temp_f5_3;
block_10:
            var_s1 = (s32) var_f0_2 | 0x80000000;
            var_s0 = &D_8005276C;
        }
        temp_f21 = *(f32 *)0x215E58;
        temp_f20_2 = (M2C_FIELD(arg0, f32 *, 0x54) / M2C_FIELD(arg0, f32 *, 0x50)) * *(f32 *)0x215E5C;
        temp_f22 = M2C_FIELD(arg0, f32 *, 0) - (func_80113BE0((f32) (*var_s0 * 4) * temp_f21) * temp_f20_2);
        p8002C1B0_2 = D_8002C1B0;
        p8002C1B0 = p8002C1B0_2;
        temp_a0 = M2C_FIELD(p8002C1B0, u8 *, 4);
        p8002C1B0_2 = D_8002C1B0;
        p8002C1B0 = p8002C1B0_2;
        temp_a1 = M2C_FIELD(p8002C1B0, u8 *, 5);
        temp = temp_a0 >> 1;
        temp_a0_2 = temp;
        temp_a1_2 = temp_a1 >> 1;
        temp_f21_2 = M2C_FIELD(arg0, f32 *, 4) + (func_801132A0((f32) (*var_s0 * 4) * temp_f21) * temp_f20_2);
        temp_f23 = D_8002D200 + (f32) (0xA0 / (s32) temp_a0);
        temp_f24 = D_8002D204 + (f32) (0xA0 / (s32) temp_a1);
        do {
            p8002C1B0_2 = D_8002C1B0;
            p8002C1B0 = p8002C1B0_2;
        } while (0);
        func_8021F8CC(temp_f22 - (f32) (s32) temp_a0_2, temp_f21_2 - (f32) (s32) temp_a1_2, temp_a0_2, temp_a1_2, temp_f22, temp_f21_2, temp_f23, temp_f24, (s32) M2C_FIELD(p8002C1B0, u8 *, 4), (s32) M2C_FIELD(p8002C1B0, u8 *, 5), M2C_FIELD(p8002C1B0, s32 *, 0xC), 0, 0, 3, 0xFF, 0xFF, 0xFF, var_s1 & 0xFF);
        if (M2C_FIELD(arg0, f32 *, 0x54) < *(f32 *)0x215E60) {
            temp_f20_3 = func_8022EC3C(*(f32 *)0x215E64);
            var_f0_3 = func_8022EC3C(*(f32 *)0x215E68);
            var_f5 = temp_f23 + temp_f20_3;
        } else {
            var_f5 = temp_f23 + 0.0f;
            var_f0_3 = 0.0f;
        }
        p8002C1B0_2 = D_8002C1B0;
        p8002C1B0 = p8002C1B0_2;
        func_8021F8CC(temp_f22 - (f32) ((u8) M2C_FIELD(D_8002C1B0, u8 *, 4) >> 1), temp_f21_2 - (f32) (s32) ((u8) M2C_FIELD(p8002C1B0, u8 *, 5) >> 1), (u32) D_8002C1B0, ((u8) M2C_FIELD(p8002C1B0, u8 *, 5) >> 1), temp_f22, temp_f21_2, var_f5, temp_f24 + var_f0_3, (s32) M2C_FIELD(D_8002C1B0, u8 *, 4), (s32) M2C_FIELD(D_8002C1B0, u8 *, 5), M2C_FIELD(D_8002C1B0, s32 *, 0xC), 0, 0, 3, 0xFF, 0xFF, 0xFF, 0x14);
    }
}
