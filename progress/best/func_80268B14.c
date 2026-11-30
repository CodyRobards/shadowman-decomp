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
extern u32 D_8004AE08;
extern u32 D_800756A0;
extern u8 D_80075AA8[];
extern u8 D_8007DB84;
s32 func_8022EFF4();
void func_80268AC0();
void func_8011BA20();

s32 func_80268B14(f32 arg0, f32 arg1, s32 arg2, u8 arg3) {
    u8 *base = D_80075AA8;
    *(f32 *)(base + 0) = arg0;
    *(f32 *)(base + 4) = arg1;
    *(s32 *)(base + 8) = 0;
    if (arg3 == 0) {
        *(s32 *)(base + 0x10) = func_8022EFF4(&D_8004AE08, 2, 0);
    } else {
        *(s32 *)(base + 0x10) = func_8022EFF4(&D_8004AE08, 3, 0);
    }
    *(s32 *)(D_80075AA8 + 0xC) = func_8022EFF4(&D_8004AE08, 0, 0);
    func_80268AC0(1, D_8007DB84);
    func_80268AC0(2, 1);
    func_80268AC0(4, 1);
    func_80268AC0(8, 1);
    func_80268AC0(0x10, 1);
    *(s32 *)(base + 0x18) = 1;
    *(s32 *)(base + 0x1C) = 0xB4;
    *(s32 *)(base + 0x38) = 1;
    *(s32 *)(base + 0x3C) = 0xB4;
    *(s32 *)(base + 0x20) = 1;
    *(s32 *)(base + 0x24) = 0xB4;
    *(s32 *)(base + 0x28) = 1;
    *(s32 *)(base + 0x2C) = 0xB4;
    *(s32 *)(base + 0x30) = 1;
    *(s32 *)(base + 0x34) = 0xB4;
    func_8011BA20(base + 0x40, 0, 0x28);
    func_8011BA20(&D_800756A0, 0, 0x400);
    return 1;
}
