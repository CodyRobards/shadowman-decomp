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

M2C_UNK func_8021E990(f32, f32, s32 *, u8, f32, f32, s32); /* extern */
s32 func_80296738(s32);                             /* extern */
extern s32 D_8002C1B0;
extern M2C_UNK D_8007BAB0;
extern M2C_UNK D_8007DB78;

void func_8029D040(void *arg0) {
    s32 unksp33;
    s32 sp30;
    M2C_UNK *var_a0;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f0_4;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f5;
    f32 temp_f5_2;
    s32 temp_v0;
    s32 var_v1;
    s32 var_v1_2;

    if (M2C_FIELD(arg0, s8 *, 0x73) == 0) {
        temp_f2 = *(f32 *)0x215C88;
        temp_f5 = M2C_FIELD(arg0, f32 *, 0x50) - temp_f2;
        temp_f0 = M2C_FIELD(arg0, f32 *, 0x54);
        if (temp_f5 < temp_f0) {
            M2C_FIELD(arg0, f32 *, 0x4C) = (f32) ((temp_f2 - (temp_f0 - temp_f5)) * M2C_FIELD(arg0, f32 *, 0xC) * *(f32 *)0x215C8C);
        } else {
            M2C_FIELD(arg0, f32 *, 0x4C) = (f32) M2C_FIELD(arg0, f32 *, 0xC);
            M2C_FIELD(arg0, s8 *, 0x73) = (s8) ((u8) M2C_FIELD(arg0, s8 *, 0x73) + 1);
        }
    }
    temp_f0_2 = M2C_FIELD(arg0, f32 *, 0x54) - M2C_FIELD(&D_8007DB78, f32 *, 0x14);
    M2C_FIELD(arg0, f32 *, 0x54) = temp_f0_2;
    if (temp_f0_2 <= 0.0f) {
        M2C_FIELD(arg0, f32 *, 0x54) = 0.0f;
    }
    M2C_FIELD(arg0, f32 *, 0) = (f32) (M2C_FIELD(arg0, f32 *, 0) + (M2C_FIELD(arg0, f32 *, 0x18) * M2C_FIELD(&D_8007DB78, f32 *, 0x14)));
    M2C_FIELD(arg0, f32 *, 4) = (f32) (M2C_FIELD(arg0, f32 *, 4) + (M2C_FIELD(arg0, f32 *, 0x1C) * M2C_FIELD(&D_8007DB78, f32 *, 0x14)));
    M2C_FIELD(arg0, f32 *, 8) = (f32) (M2C_FIELD(arg0, f32 *, 8) + (M2C_FIELD(arg0, f32 *, 0x20) * M2C_FIELD(&D_8007DB78, f32 *, 0x14)));
    M2C_FIELD(arg0, f32 *, 0x1C) = (f32) (M2C_FIELD(arg0, f32 *, 0x1C) - (M2C_FIELD(&D_8007DB78, f32 *, 0x14) * *(f32 *)0x215C90));
    M2C_FIELD(arg0, f32 *, 0x4C) = (f32) (M2C_FIELD(arg0, f32 *, 0x4C) + *(f32 *)0x215C94);
    temp_v0 = func_80296738(M2C_FIELD(arg0, s32 *, 0x6C));
    D_8002C1B0 = temp_v0;
    if (temp_v0 != 0) {
        temp_f0_3 = (M2C_FIELD(arg0, f32 *, 0x54) / M2C_FIELD(arg0, f32 *, 0x50)) * *(f32 *)0x215C98;
        temp_f5_2 = *(f32 *)0x215C9C;
        if (temp_f5_2 <= temp_f0_3) {
            var_v1 = (s32) (temp_f0_3 - temp_f5_2) | 0x80000000;
            var_a0 = &D_8007BAB0;
        } else {
            var_v1 = (s32) temp_f0_3;
            var_a0 = (M2C_UNK *)0x80080000;
        }
        sp30 = var_v1;
        M2C_FIELD(var_a0, u8 *, 3) = unksp33;
        if (D_8002C1B0 != 0) {
            temp_f2_2 = *(f32 *)0x215CA4;
            temp_f0_4 = M2C_FIELD(arg0, f32 *, 0x58);
            if (!(temp_f2_2 <= temp_f0_4)) {
                var_v1_2 = (s32) temp_f0_4 * 0x10;
            } else {
                var_v1_2 = ((s32) (temp_f0_4 - temp_f2_2) | 0x80000000) * 0x10;
            }
            func_8021E990(M2C_FIELD(arg0, f32 *, 0), M2C_FIELD(arg0, f32 *, 4), &D_8002C1B0, M2C_FIELD(var_a0, u8 *, 3), M2C_FIELD(arg0, f32 *, 8), M2C_FIELD(arg0, f32 *, 0x4C) * *(f32 *)0x215CA8, D_8002C1B0 + var_v1_2);
        }
    }
}
