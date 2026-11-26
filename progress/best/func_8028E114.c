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

s32 func_80113AD0();                             /* extern */
M2C_UNK func_80270090(s32, u16);                    /* extern */
extern void *D_8006A4FC;
extern void *D_8007AFF8;

void func_8028E114(s32 arg0) {
    f32 temp_fv0f;
    f32 temp_fv1;
    s16 temp_v0;
    u16 temp_a1;

    temp_a1 = (u16) M2C_FIELD(D_8007AFF8, s16 *, 0xA2);
    temp_v0 = temp_a1 - 1;
    if (M2C_FIELD(D_8007AFF8, s16 *, 0xA2) <= 0) {
        M2C_FIELD(D_8007AFF8, s16 *, 0xA2) = (s16) (s32) M2C_FIELD(D_8007AFF8, f32 *, 0xC4);
        M2C_FIELD(D_8007AFF8, f32 *, 0xBC) = *(f32 *)(f32 *)0x2154FC;
        if ((func_80113AD0(temp_a1) & 0x3F) >= 0x20) {
            M2C_FIELD(D_8007AFF8, f32 *, 0xBC) = *(f32 *)(f32 *)0x215500;
        }
        M2C_FIELD(D_8007AFF8, f32 *, 0xCC) = *(f32 *)(f32 *)0x215504;
        temp_fv1 = M2C_FIELD(D_8006A4FC, f32 *, 0x28);
        temp_fv0f = M2C_FIELD(D_8007AFF8, f32 *, 0xB4);
        if (((temp_fv0f < temp_fv1) || ((u32) (M2C_FIELD(D_8007AFF8, u16 *, 0x92) - 1) < 2U)) && ((temp_fv0f - *(f32 *)0x215508) < temp_fv1)) {
            M2C_FIELD(D_8007AFF8, f32 *, 0xCC) = *(f32 *)(f32 *)0x21550C;
        }
        if (M2C_FIELD(D_8007AFF8, u16 *, 0x92) != 0) {
            M2C_FIELD(D_8007AFF8, f32 *, 0xC8) = *(f32 *)(f32 *)0x215510;
            if ((func_80113AD0() & 0x3F) >= 0x20) {
                M2C_FIELD(D_8007AFF8, f32 *, 0xC8) = *(f32 *)(f32 *)0x215514;
            }
        }
    } else {
        M2C_FIELD(D_8007AFF8, s16 *, 0xA2) = temp_v0;
        if ((temp_v0 << 0x10) == 0) {
            func_80270090(arg0 & 0xFF, temp_a1);
        }
    }
}
