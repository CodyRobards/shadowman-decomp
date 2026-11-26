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

s32 func_80113AD0();                                /* extern */
f32 func_80271E98(f32, void *, u8);                 /* extern */
extern void *D_8006A4FC;
extern f32 D_80075590;
extern void *D_8007AFF8;

void func_8027CBC8(void) {
    f32 temp_fs0;
    f32 temp_fv0;
    u16 temp_v0;

    temp_v0 = M2C_FIELD(D_8007AFF8, u16 *, 0xA4);
    M2C_FIELD(D_8007AFF8, u16 *, 0xA4) = (u16) (temp_v0 - 1);
    if (temp_v0 & 0x8000) {
        temp_fs0 = *(f32 *)0x2146C0;
        temp_fv0 = func_80271E98(temp_fs0, D_8007AFF8, M2C_FIELD(D_8007AFF8, u8 *, 0x3B));
        if ((temp_fv0 != *(f32 *)0x2146C4) && (temp_fv0 < temp_fs0)) {
            M2C_FIELD(D_8007AFF8, f32 *, 0xBC) = *(f32 *)(f32 *)0x2146C8;
            M2C_FIELD(D_8007AFF8, u16 *, 0xA4) = (u16) ((func_80113AD0() % 20) + 0x14);
        } else {
            M2C_FIELD(D_8007AFF8, u16 *, 0xA4) = (u16) ((func_80113AD0() % 20) + 0x14);
            if (D_80075590 < M2C_FIELD(D_8006A4FC, f32 *, 0x28)) {
                M2C_FIELD(D_8007AFF8, f32 *, 0xBC) = *(f32 *)(f32 *)0x2146CC;
            } else {
                M2C_FIELD(D_8007AFF8, f32 *, 0xBC) = *(f32 *)(f32 *)0x2146D0;
            }
        }
    }
    M2C_FIELD(D_8006A4FC, f32 *, 0x10) = (f32) M2C_FIELD(D_8007AFF8, f32 *, 0xBC);
}
