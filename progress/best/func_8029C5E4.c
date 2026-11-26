/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */
#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

extern float D_8007DB8C;
s32 func_8021E990(f32, f32, s32 *, u8, f32, f32, s32); /* extern */
s32 func_80296738();
s32 func_80297174();
extern s32 D_8002C1B0;
extern char D_8007BAB4[];
extern char D_8007DB78[];

void func_8029C5E4(void *arg0) {
    s32 unksp33;
    s32 sp30;
    s32 *var_a0;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f2;
    f32 temp_f3;
    f32 temp_f7;
    s32 var_v1;
    s32 var_v1_2;

    M2C_FIELD(arg0, f32 *, 0) += (M2C_FIELD(arg0, f32 *, 0x18) * D_8007DB8C);
    M2C_FIELD(arg0, f32 *, 4) += (M2C_FIELD(arg0, f32 *, 0x1C) * D_8007DB8C);
    M2C_FIELD(arg0, f32 *, 8) += (M2C_FIELD(arg0, f32 *, 0x20) * D_8007DB8C);
    M2C_FIELD(arg0, f32 *, 0x1C) -= (D_8007DB8C * *(f32 *)0x215C34);
    func_80297174(arg0, 0x3F63D70A);
    temp_f0 = M2C_FIELD(arg0, f32 *, 0x54) - D_8007DB8C;
    M2C_FIELD(arg0, f32 *, 0x54) = temp_f0;
    if (temp_f0 <= 0.0f) {
        M2C_FIELD(arg0, f32 *, 0x54) = 0.0f;
    }
    temp_f0_2 = (M2C_FIELD(arg0, f32 *, 0x54) / M2C_FIELD(arg0, f32 *, 0x50)) * *(f32 *)0x215C38;
    temp_f7 = *(f32 *)0x215C3C;
    D_8002C1B0 = func_80296738(7);
    if (!(temp_f7 <= temp_f0_2)) {
        var_v1 = (s32) temp_f0_2;
        var_a0 = (s32 *)0x80080000;
    } else {
        var_v1 = (s32) (temp_f0_2 - temp_f7) | 0x80000000;
        var_a0 = D_8007BAB4;
    }
    sp30 = var_v1;
    M2C_FIELD(var_a0, u8 *, 3) = unksp33;
    if (D_8002C1B0 != 0) {
        temp_f3 = *(f32 *)0x215C44;
        temp_f2 = M2C_FIELD(arg0, f32 *, 0x58);
        if (!(temp_f3 <= temp_f2)) {
            var_v1_2 = (s32) temp_f2 * 0x10;
        } else {
            var_v1_2 = ((s32) (temp_f2 - temp_f3) | 0x80000000) * 0x10;
        }
        func_8021E990(M2C_FIELD(arg0, f32 *, 0), M2C_FIELD(arg0, f32 *, 4), &D_8002C1B0, M2C_FIELD(var_a0, u8 *, 3), M2C_FIELD(arg0, f32 *, 8), M2C_FIELD(arg0, f32 *, 0x4C) * *(f32 *)0x215C4C, D_8002C1B0 + var_v1_2);
    }
}
