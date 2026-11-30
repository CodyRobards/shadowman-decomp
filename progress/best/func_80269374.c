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

M2C_UNK func_801186D0(M2C_UNK *, M2C_UNK *, s32);   /* extern */
M2C_UNK func_8021F8CC(f32, f32, void *, M2C_UNK, M2C_UNK, M2C_UNK, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32); /* extern */
M2C_UNK func_80221CE8(M2C_UNK *, M2C_UNK *, M2C_UNK, s16, s32, M2C_UNK, f32, f32); /* extern */
extern M2C_UNK D_100F80;
extern M2C_UNK D_20E204;
extern M2C_UNK D_8002D200;
extern M2C_UNK D_80075AA8;

s32 func_80269374(void) {
    s32 unksp59;
    s32 unksp5A;
    s32 unksp5B;
    u8 sp40[0x18];
    s32 sp58;
    f32 temp_f20;
    f32 temp_f2;

    temp_f20 = *(f32 *)0x20E20C;
    sp58 = M2C_FIELD(&D_80075AA8, u8 *, 0x6B) | 0x80808000;
    func_8021F8CC(*(f32 *)0x20E210, M2C_FIELD(&D_80075AA8, f32 *, 4) + temp_f20, &D_8002D200 + 4, 0x80808000, 0, 0, M2C_FIELD(&D_8002D200, f32 *, 0), M2C_FIELD(&D_8002D200, f32 *, 4), 0x18, 0x18, M2C_FIELD(M2C_FIELD(&D_80075AA8, M2C_UNK **, 0xC), s32 *, 4) + 0x200, M2C_FIELD(M2C_FIELD(&D_80075AA8, M2C_UNK **, 0xC), s32 *, 4), 0, 1, (s32) (u8) sp58, (s32) unksp59, (s32) unksp5A, (s32) unksp5B);
    func_801186D0(sp40, &D_20E204, M2C_FIELD(&D_80075AA8, s32 *, 0x8C));
    temp_f2 = *(f32 *)0x20E218;
    func_80221CE8(&D_100F80, sp40, 0x1A, (s16) (s32) (M2C_FIELD(&D_80075AA8, f32 *, 4) + temp_f20 + *(f32 *)0x20E214), 0, M2C_UNALIGNED32(sp58), temp_f2, temp_f2);
    return 1;
}
