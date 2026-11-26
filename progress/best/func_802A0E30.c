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

f32 func_801132A0(f32);                             /* extern */
f32 func_80113BE0(f32);                             /* extern */
void *func_8021E37C(M2C_UNK);                       /* extern */
M2C_UNK func_8022E6D0(void *, s32, M2C_UNK, void *); /* extern */
s32 func_80296738(M2C_UNK);                         /* extern */
extern s32 D_8002C1B0;
extern M2C_UNK D_8007DB78;

/* Warning: Gap in callee-saved word stack region.
 * Saved: [0x10, 0x14, 0x18, 0x1c, 0x28, 0x2c], gap at: 0x20. */
void func_802A0E30(void *arg0) {
    M2C_UNK var_a2;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f20;
    f32 temp_f20_2;
    f32 temp_f21;
    f32 temp_f7;
    f32 temp_f7_2;
    f32 temp_f7_3;
    s32 temp_f5;
    s32 temp_f5_2;
    s32 temp_f5_3;
    s32 temp_f5_4;
    s32 temp_s2;
    s32 temp_v0;
    s32 var_a0;
    s32 var_a0_2;
    void *temp_v0_2;
    void *temp_v1;

    M2C_FIELD(arg0, f32 *, 0) = (f32) (M2C_FIELD(arg0, f32 *, 0) + (M2C_FIELD(arg0, f32 *, 0x18) * M2C_FIELD(&D_8007DB78, f32 *, 0x14)));
    M2C_FIELD(arg0, f32 *, 4) = (f32) (M2C_FIELD(arg0, f32 *, 4) + (M2C_FIELD(arg0, f32 *, 0x1C) * M2C_FIELD(&D_8007DB78, f32 *, 0x14)));
    M2C_FIELD(arg0, f32 *, 0x2C) = (f32) (M2C_FIELD(arg0, f32 *, 0x2C) + M2C_FIELD(arg0, f32 *, 0x38));
    M2C_FIELD(arg0, f32 *, 0x1C) = (f32) (M2C_FIELD(arg0, f32 *, 0x1C) * *(f32 *)0x215F2C);
    M2C_FIELD(arg0, f32 *, 0x4C) = (f32) (((M2C_FIELD(arg0, f32 *, 0x58) / M2C_FIELD(arg0, f32 *, 0x50)) * M2C_FIELD(arg0, f32 *, 0xC)) + *(f32 *)0x215F30);
    M2C_FIELD(arg0, f32 *, 8) = (f32) (M2C_FIELD(arg0, f32 *, 8) + (M2C_FIELD(arg0, f32 *, 0x20) * M2C_FIELD(&D_8007DB78, f32 *, 0x14)));
    temp_f0 = M2C_FIELD(arg0, f32 *, 0x58) + (M2C_FIELD(arg0, f32 *, 0x5C) * M2C_FIELD(&D_8007DB78, f32 *, 0x14));
    temp_f7 = (f32) (s32) (M2C_FIELD(arg0, f32 *, 0x50) - *(f32 *)0x215F34);
    M2C_FIELD(arg0, f32 *, 0x58) = temp_f0;
    if (temp_f7 < temp_f0) {
        M2C_FIELD(arg0, f32 *, 0x58) = temp_f7;
        M2C_FIELD(arg0, f32 *, 0x54) = 0.0f;
    }
    temp_v0 = func_80296738(0x2D);
    D_8002C1B0 = temp_v0;
    if (temp_v0 != 0) {
        temp_v0_2 = func_8021E37C(4);
        if (temp_v0_2 != NULL) {
            temp_f20 = *(f32 *)0x215F38;
            temp_s2 = (s32) M2C_FIELD(arg0, f32 *, 0x58);
            temp_f21 = *(f32 *)0x215F3C;
            temp_f20_2 = M2C_FIELD(arg0, f32 *, 0x4C) * (func_801132A0(M2C_FIELD(arg0, f32 *, 0x2C) * temp_f20) * temp_f21);
            temp_f0_2 = func_80113BE0(M2C_FIELD(arg0, f32 *, 0x2C) * temp_f20) * temp_f21;
            M2C_FIELD(temp_v0_2, s16 *, 4) = 0;
            M2C_FIELD(temp_v0_2, s16 *, 0x14) = 0;
            M2C_FIELD(temp_v0_2, s16 *, 0x24) = 0;
            M2C_FIELD(temp_v0_2, s16 *, 0x34) = 0;
            temp_f5 = (s32) temp_f20_2;
            temp_f5_2 = (s32) -temp_f20_2;
            temp_f7_2 = M2C_FIELD(arg0, f32 *, 0x4C) * temp_f0_2;
            M2C_FIELD(temp_v0_2, s16 *, 0) = (s16) temp_f5;
            M2C_FIELD(temp_v0_2, s16 *, 0x12) = (s16) temp_f5_2;
            M2C_FIELD(temp_v0_2, s16 *, 0x20) = (s16) temp_f5_2;
            M2C_FIELD(temp_v0_2, s16 *, 0x32) = (s16) temp_f5;
            temp_f5_3 = (s32) temp_f7_2;
            M2C_FIELD(temp_v0_2, s16 *, 2) = (s16) temp_f5_3;
            M2C_FIELD(temp_v0_2, s16 *, 0x10) = (s16) temp_f5_3;
            temp_f5_4 = (s32) -temp_f7_2;
            M2C_FIELD(temp_v0_2, s16 *, 0x22) = (s16) temp_f5_4;
            M2C_FIELD(temp_v0_2, s16 *, 0x30) = (s16) temp_f5_4;
            temp_f0_3 = (M2C_FIELD(arg0, f32 *, 0x54) / M2C_FIELD(arg0, f32 *, 0x50)) * *(f32 *)0x215F40;
            temp_f7_3 = *(f32 *)0x215F44;
            if (temp_f7_3 <= temp_f0_3) {
                var_a0 = (s32) (temp_f0_3 - temp_f7_3) | 0x80000000;
            } else {
                var_a0 = (s32) temp_f0_3;
            }
            if (M2C_FIELD(arg0, u8 *, 0x72) & 2) {
                var_a0_2 = (var_a0 & 0xFF) - 0x100;
            } else {
                var_a0_2 = (var_a0 & 0xFF) * 0x01010101;
            }
            M2C_FIELD(temp_v0_2, s16 *, 6) = 0;
            temp_v1 = (temp_s2 * 0x10) + D_8002C1B0;
            M2C_FIELD(temp_v0_2, s16 *, 0xA) = 0;
            M2C_FIELD(temp_v0_2, s32 *, 0xC) = var_a0_2;
            M2C_FIELD(temp_v0_2, s16 *, 0x16) = 0;
            M2C_FIELD(temp_v0_2, s16 *, 8) = (s16) (M2C_FIELD(temp_v1, u8 *, 4) << 6);
            M2C_FIELD(temp_v0_2, s16 *, 0x18) = (s16) (M2C_FIELD(temp_v1, u8 *, 4) << 6);
            M2C_FIELD(temp_v0_2, s32 *, 0x1C) = var_a0_2;
            M2C_FIELD(temp_v0_2, s16 *, 0x26) = 0;
            M2C_FIELD(temp_v0_2, s16 *, 0x28) = 0;
            M2C_FIELD(temp_v0_2, s16 *, 0x1A) = (s16) (M2C_FIELD(temp_v1, u8 *, 5) << 6);
            M2C_FIELD(temp_v0_2, s32 *, 0x2C) = var_a0_2;
            M2C_FIELD(temp_v0_2, s16 *, 0x36) = 0;
            M2C_FIELD(temp_v0_2, s16 *, 0x3A) = 0;
            M2C_FIELD(temp_v0_2, s16 *, 0x38) = 0;
            M2C_FIELD(temp_v0_2, s32 *, 0x3C) = var_a0_2;
            M2C_FIELD(temp_v0_2, s16 *, 0x2A) = (s16) (M2C_FIELD(temp_v1, u8 *, 5) << 6);
            var_a2 = 0x46;
            if (M2C_FIELD(arg0, u8 *, 0x72) & 2) {
                var_a2 = 6;
            }
            func_8022E6D0(temp_v0_2, temp_s2, var_a2, arg0);
        }
    }
}
