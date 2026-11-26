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

M2C_UNK func_8021E990(f32, f32, s32, u32, f32, f32, f32, f32, s32, s32, s32, s32, s32); /* extern */
s32 func_80296738(s32);                             /* extern */
M2C_UNK func_80297174(s32);                         /* extern */
extern s32 D_8002C1B0;
extern M2C_UNK D_8007DB78;

void func_8029BCE4(void *arg0) {
    s32 sp31;
    s32 sp32;
    s32 sp33;
    u8 sp30;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f5;
    f32 temp_f5_2;
    s32 *var_v0;
    s32 temp_a0;
    s32 temp_v0;
    s32 var_a0;
    s32 var_v1_2;
    u32 var_a1;

    M2C_FIELD(arg0, f32 *, 0) = (f32) (M2C_FIELD(arg0, f32 *, 0) + (M2C_FIELD(arg0, f32 *, 0x18) * M2C_FIELD(&D_8007DB78, f32 *, 0x14)));
    M2C_FIELD(arg0, f32 *, 4) = (f32) (M2C_FIELD(arg0, f32 *, 4) + (M2C_FIELD(arg0, f32 *, 0x1C) * M2C_FIELD(&D_8007DB78, f32 *, 0x14)));
    M2C_FIELD(arg0, f32 *, 8) = (f32) (M2C_FIELD(arg0, f32 *, 8) + (M2C_FIELD(arg0, f32 *, 0x20) * M2C_FIELD(&D_8007DB78, f32 *, 0x14)));
    func_80297174(M2C_FIELD(arg0, s32 *, 0x5C));
    if (!(M2C_FIELD(arg0, u8 *, 0x72) & 1)) {
        M2C_FIELD(arg0, f32 *, 0x1C) = (f32) (M2C_FIELD(arg0, f32 *, 0x1C) - (M2C_FIELD(&D_8007DB78, f32 *, 0x14) * *(f32 *)0x215BC8));
    }
    M2C_FIELD(arg0, f32 *, 0x4C) = (f32) ((M2C_FIELD(arg0, f32 *, 0x54) / M2C_FIELD(arg0, f32 *, 0x50)) * M2C_FIELD(arg0, f32 *, 0xC));
    temp_f0 = M2C_FIELD(arg0, f32 *, 0x54) - M2C_FIELD(&D_8007DB78, f32 *, 0x14);
    M2C_FIELD(arg0, f32 *, 0x54) = temp_f0;
    if (temp_f0 <= 0.0f) {
        M2C_FIELD(arg0, f32 *, 0x54) = 0.0f;
    }
    temp_v0 = func_80296738(M2C_FIELD(arg0, s32 *, 0x6C));
    D_8002C1B0 = temp_v0;
    if (temp_v0 != 0) {
        temp_f0_2 = (M2C_FIELD(arg0, f32 *, 0x54) / M2C_FIELD(arg0, f32 *, 0x50)) * M2C_FIELD(arg0, f32 *, 0x10);
        temp_f5 = *(f32 *)0x215BCC;
        if (temp_f5 <= temp_f0_2) {
            var_a0 = (s32) (temp_f0_2 - temp_f5) | 0x80000000;
        } else {
            var_a0 = (s32) temp_f0_2;
        }
        var_a1 = 0;
        do {
            M2C_FIELD(((u8 *)((u8 *)&sp30 + var_a1 * 4)), s8 *, 3) = (s8) var_a0;
            M2C_FIELD(((u8 *)((u8 *)&sp30 + var_a1 * 4)), s8 *, 2) = (s8) var_a0;
            M2C_FIELD(((u8 *)((u8 *)&sp30 + var_a1 * 4)), s8 *, 1) = (s8) var_a0;
            M2C_FIELD(((u8 *)((u8 *)&sp30 + var_a1 * 4)), u8 *, 0) = (u8) var_a0;
            var_a1 += 1;
        } while (var_a1 < 4U);
        temp_f0_3 = M2C_FIELD(arg0, f32 *, 0x58);
        temp_f5_2 = *(f32 *)0x215BD0;
        if (temp_f5_2 <= temp_f0_3) {
            var_v1_2 = (s32) (temp_f0_3 - temp_f5_2) | 0x80000000;
            var_v0 = &D_8002C1B0;
        } else {
            var_v1_2 = (s32) temp_f0_3;
            var_v0 = (s32 *)0x80030000;
        }
        temp_a0 = *var_v0;
        if (temp_a0 != 0) {
            func_8021E990(M2C_FIELD(arg0, f32 *, 0), M2C_FIELD(arg0, f32 *, 4), temp_a0, var_a1, M2C_FIELD(arg0, f32 *, 8), M2C_FIELD(arg0, f32 *, 0x4C), M2C_FIELD(arg0, f32 *, 0x4C), *(f32 *)0x215BD4, (s32) sp30, (s32) sp31, (s32) sp32, (s32) sp33, temp_a0 + (var_v1_2 * 0x10));
        }
    }
}
