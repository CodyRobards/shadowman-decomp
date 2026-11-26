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

M2C_UNK func_80270090(s32, void *, s32);            /* extern */
M2C_UNK func_80277400(u8);                          /* extern */
M2C_UNK func_802776D8(u8, void *, s32);             /* extern */
extern s32 D_80036944;
extern u8 D_80052777;
extern void *D_8006A4FC;
extern void *D_8007AFF8;

s32 func_80270430(s32 arg0) {
    f32 temp_fv1;
    s16 temp_v1;
    s32 var_a0;
    s32 var_v0;
    u16 temp_v0;

    if (M2C_FIELD(D_8007AFF8, u8 *, 0x3C) == 3) {
        temp_v1 = M2C_FIELD(D_8007AFF8, s16 *, 0x1A);
        M2C_FIELD(D_8007AFF8, f32 *, 0x70) = (f32) M2C_FIELD(((temp_v1 * 0x34) + D_80036944), f32 *, 4);
        M2C_FIELD(D_8007AFF8, f32 *, 0x74) = (f32) M2C_FIELD(((temp_v1 * 0x34) + D_80036944), f32 *, 8);
        temp_fv1 = M2C_FIELD(((temp_v1 * 0x34) + D_80036944), f32 *, 0xC);
        M2C_FIELD(D_8007AFF8, f32 *, 0x78) = temp_fv1;
        if ((fabsf(M2C_FIELD(D_8006A4FC, f32 *, 0x24) - M2C_FIELD(D_8007AFF8, f32 *, 0x70)) + fabsf(M2C_FIELD(D_8006A4FC, f32 *, 0x2C) - temp_fv1)) < *(f32 *)0x213F4C) {
            temp_v0 = (u16) M2C_FIELD(D_8007AFF8, s16 *, 0x1A);
            M2C_FIELD(D_8007AFF8, u16 *, 0x16) = temp_v0;
            var_a0 = arg0 & 0xFF;
            if ((s16) temp_v0 == M2C_FIELD(D_8007AFF8, s16 *, 0x20)) {
                M2C_FIELD(D_8007AFF8, s16 *, 0x20) = -1;
            }
            M2C_FIELD(D_8007AFF8, s16 *, 0x22) = -1;
            M2C_FIELD(D_8007AFF8, u8 *, 0x54) = 0U;
            goto block_8;
        }
        M2C_FIELD(D_8007AFF8, s32 *, 0x44) = (s32) (M2C_FIELD(D_8007AFF8, s32 *, 0x44) | 0x40);
        func_802776D8(M2C_FIELD(D_8007AFF8, u8 *, 0x3B), D_8007AFF8, arg0);
        func_80277400(M2C_FIELD(D_8007AFF8, u8 *, 0x3B));
        return 0;
    }
    M2C_FIELD(D_8007AFF8, u8 *, 0x54) = (u8) (M2C_FIELD(D_8007AFF8, u8 *, 0x54) - D_80052777);
    var_v0 = 0;
    if ((s8) M2C_FIELD(D_8007AFF8, u8 *, 0x54) <= 0) {
        var_a0 = arg0 & 0xFF;
        M2C_FIELD(D_8007AFF8, s32 *, 0x48) = (s32) (M2C_FIELD(D_8007AFF8, s32 *, 0x48) & ~0x200);
block_8:
        func_80270090(var_a0, D_8007AFF8, arg0);
        var_v0 = 1;
    }
    return var_v0;
}
