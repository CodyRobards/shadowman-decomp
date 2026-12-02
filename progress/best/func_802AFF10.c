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

s32 func_80109918();
s32 func_802A7CD4();

typedef struct {
    char pad0[0x1C];
    s32 m1C;
    char pad20[0x18];
    f32 m38;
    char pad3C[0xC];
    u8 m48;
    u8 m49;
    s8 m4A;
    char pad4B[0x5];
    u8 m50;
} Rec_func_802AFF10_arg0;

void func_802AFF10(void *arg0, s32 arg1, s32 arg2) {
    func_802A7CD4(arg0, arg1, arg2);
    (((Rec_func_802AFF10_arg0 *) arg0)->m48) = 0xFF;
    (((Rec_func_802AFF10_arg0 *) arg0)->m49) = 0xC8;
    (((Rec_func_802AFF10_arg0 *) arg0)->m50) |= 1;
    (((Rec_func_802AFF10_arg0 *) arg0)->m4A) = 0;
    (((Rec_func_802AFF10_arg0 *) arg0)->m38) = *(f32 *)(f32 *)0x216838;
    (((Rec_func_802AFF10_arg0 *) arg0)->m1C) = func_80109918(arg0 + 0x54, 0x7F, *(s16 *)0x216C2C);
}
