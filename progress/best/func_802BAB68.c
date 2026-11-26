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

M2C_UNK func_802398C8(void *, M2C_UNK *, void *);   /* extern */
M2C_UNK func_80239A3C(f32);                         /* extern */
M2C_UNK func_8023B094(M2C_UNK *);                   /* extern */
M2C_UNK func_802685F4();                            /* extern */
extern M2C_UNK D_8002D390;
extern f32 D_80044E94;
extern M2C_UNK D_800453D8;
extern M2C_UNK D_80075568;
extern s32 D_800755F8;

void func_802BAB68(void) {
    void *temp_a0;

    func_802685F4();
    M2C_FIELD(&D_80075568, f32 *, 0xC) = (f32) M2C_FIELD(&D_800453D8, f32 *, 0x54);
    M2C_FIELD(&D_80075568, f32 *, 0x14) = (f32) M2C_FIELD(&D_800453D8, f32 *, 0x5C);
    M2C_FIELD(&D_80075568, f32 *, 0x10) = (f32) M2C_FIELD(&D_800453D8, f32 *, 0x58);
    M2C_FIELD(&D_80075568, f32 *, 0x24) = (f32) M2C_FIELD(&D_800453D8, f32 *, 0x48);
    M2C_FIELD(&D_80075568, f32 *, 0x28) = (f32) M2C_FIELD(&D_800453D8, f32 *, 0x4C);
    M2C_FIELD(&D_80075568, f32 *, 0x2C) = (f32) M2C_FIELD(&D_800453D8, f32 *, 0x50);
    func_8023B094(&D_80075568);
    if ((D_800755F8 != 0) && (D_80044E94 != 0.0f)) {
        func_80239A3C(D_80044E94);
        temp_a0 = &D_80075568 + 0x34;
        func_802398C8(temp_a0, &D_8002D390, temp_a0);
        return;
    }
    D_80044E94 = 0.0f;
}
