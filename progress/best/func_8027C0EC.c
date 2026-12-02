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

s32 func_80113AD0();                                /* extern */
f32 func_802759C4(f32);                     /* extern */
M2C_UNK func_802A5EC4(f32 *, f32 *, M2C_UNK *, M2C_UNK, s32, s32); /* extern */
extern M2C_UNK D_2178AC;
extern void *D_8006A4FC;
extern M2C_UNK D_80075568;
extern void *D_8007AFF8;

/* Warning: Gap in callee-saved word stack region.
 * Saved: [0x38, 0x3c, 0x40, 0x50, 0x54], gap at: 0x44. */
void func_8027C0EC(void) {
    M2C_UNK *__base_D_2178AC;
    M2C_UNK *__base_D_80075568;
    f32 sp18[3];
    f32 sp28[3];
    f32 temp_fa0;
    f32 temp_fs0;
    f32 temp_fs0_2;
    f32 temp_fs0f;
    f32 temp_fv1;
    s32 temp_v1;
    f32 temp;

    temp = *(f32 *)0x214620;
    temp_fs0f = temp;
    sp28[0] = M2C_FIELD(D_8006A4FC, f32 *, 0x24);
    sp28[1] = M2C_FIELD(D_8006A4FC, f32 *, 0x28) + temp_fs0f;
    sp28[2] = M2C_FIELD(D_8006A4FC, f32 *, 0x2C);
    temp_fs0 = (f32) ((func_80113AD0() % 30) + 1);
    temp_v1 = func_80113AD0() % 30;
    temp_fv1 = *(f32 *)0x214624;
    do { temp_fs0_2 = temp_fs0 - temp_fv1; } while (0);
    do { do { do { do { __base_D_80075568 = &D_80075568; } while (0); } while (0); } while (0); } while (0);
    sp18[0] = (M2C_FIELD(__base_D_80075568, f32 *, 0x24) - M2C_FIELD(D_8006A4FC, f32 *, 0x24)) + temp_fs0_2;
    temp_fa0 = ((M2C_FIELD(__base_D_80075568, f32 *, 0x28) - M2C_FIELD(D_8006A4FC, f32 *, 0x28)) - temp_fs0f) + ((f32) (temp_v1 + 1) - temp_fv1);
    sp18[1] = temp_fa0;
    sp18[2] = (M2C_FIELD(__base_D_80075568, f32 *, 0x2C) - M2C_FIELD(D_8006A4FC, f32 *, 0x2C)) - temp_fs0_2;
    sp18[1] = func_802759C4(temp_fa0);
    __base_D_2178AC = &D_2178AC;
    func_802A5EC4(sp28, sp18, __base_D_2178AC, 0, 1, (s32) M2C_FIELD(D_8007AFF8, u8 *, 0x40));
}
