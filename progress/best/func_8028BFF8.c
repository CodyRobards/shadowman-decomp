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

M2C_UNK func_8028C0E8(void);                         /* extern */
extern void *D_8006A4FC;
extern void *D_8007AFF8;
extern M2C_UNK D_8007B220;

void func_8028BFF8(void) {
    u16 temp_a0;

    temp_a0 = M2C_FIELD(D_8007AFF8, u16 *, 0x90);
    if (temp_a0 == 1) {
        if (M2C_FIELD(D_8007AFF8, u16 *, 0x92) == temp_a0) {
            M2C_FIELD(D_8007AFF8, u16 *, 0x92) = 0U;
            M2C_FIELD(D_8006A4FC, f32 *, 0x28) = (f32) M2C_FIELD(D_8007AFF8, f32 *, 0xB4);
        }
        M2C_FIELD(D_8007AFF8, f32 *, 0xB4) = (f32) M2C_FIELD(D_8006A4FC, f32 *, 0x28);
        func_8028C0E8();
        if (M2C_FIELD(D_8007AFF8, f32 *, 0xB0) == *(f32 *)0x215334) {
            M2C_FIELD(D_8006A4FC, s32 *, 0x24) = (s32) M2C_FIELD(&D_8007B220, s32 *, 0);
            M2C_FIELD(D_8006A4FC, f32 *, 0x28) = (f32) M2C_FIELD(&D_8007B220, f32 *, 4);
            M2C_FIELD(D_8006A4FC, s32 *, 0x2C) = (s32) M2C_FIELD(&D_8007B220, s32 *, 8);
            M2C_FIELD(D_8007AFF8, u16 *, 0x90) = 0U;
            return;
        }
        M2C_FIELD(&D_8007B220, s32 *, 0) = (s32) M2C_FIELD(D_8006A4FC, s32 *, 0x24);
        M2C_FIELD(&D_8007B220, f32 *, 4) = (f32) M2C_FIELD(D_8006A4FC, f32 *, 0x28);
        M2C_FIELD(&D_8007B220, s32 *, 8) = (s32) M2C_FIELD(D_8006A4FC, s32 *, 0x2C);
        M2C_FIELD(D_8006A4FC, f32 *, 0x28) = (f32) M2C_FIELD(D_8007AFF8, f32 *, 0xB0);
    }
}
