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
s32 func_80296698();
s32 func_80296738();
void func_80297174();
void func_8021E990(f32, f32, u8, u8, f32, f32, f32, f32, s32, s32, s32, s32, s32);
extern s32 D_8002C1B0;
extern u8 D_800619F0[];
extern u8 D_8007DB78[];

void func_8029BA98(u8 *arg0)
{
  u8 *D_800619F0_base;
    u8 *s1;
    f32 t;
    s32 r;
    s32 idx;

    s1 = D_8007DB78;
    do { *(f32 *) (arg0 + 0x0) += *(f32 *) (arg0 + 0x18) * *(f32 *) (s1 + 0x14);
    *(f32 *) (arg0 + 0x4) += *(f32 *) (arg0 + 0x1C) * *(f32 *) (s1 + 0x14); } while (0);
    *(f32 *) (arg0 + 0x8) += *(f32 *) (arg0 + 0x20) * *(f32 *) (D_8007DB78 + 0x14);
    func_80297174(arg0, *(s32 *) (arg0 + 0x5C));
    if (!(arg0[0x72] & 1))
    {
        *(f32 *) (arg0 + 0x1C) -= *(f32 *) (s1 + 0x14) * *(f32 *) 0x215BB8;
    }
    *(f32 *) (arg0 + 0x4C) = (*(f32 *) (arg0 + 0x54) / *(f32 *) (arg0 + 0x50)) * *(f32 *) (arg0 + 0xC);
    t = *(f32 *) (arg0 + 0x54) - *(f32 *) (s1 + 0x14);
    *(f32 *) (arg0 + 0x54) = t;
    if (t <= 0.0f)
    {
        *(f32 *) (arg0 + 0x54) = 0.0f;
    }
    r = func_80296738(*(s32 *) (arg0 + 0x6C));
    D_8002C1B0 = r;
    if (r != 0)
    {
        (void)&idx;
        idx = (s32) *(f32 *) (arg0 + 0x58);
        if (idx >= func_80296698(*(s32 *) (arg0 + 0x6C)))
        {
            *(f32 *) (arg0 + 0x54) = 0.0f;
            return;
        }
        if (D_8002C1B0 != 0)
        {
            do { D_800619F0_base = D_800619F0; func_8021E990(*(f32 *) (arg0 + 0x0), *(f32 *) (arg0 + 0x4), D_800619F0_base[0], D_800619F0_base[1],
                          *(f32 *) (arg0 + 0x8), *(f32 *) (arg0 + 0x4C), *(f32 *) (arg0 + 0x4C),
                          *(f32 *) 0x215BBC, D_800619F0_base[0], D_800619F0_base[1], D_800619F0_base[2], D_800619F0_base[3],
                          D_8002C1B0 + (idx * 0x10)); } while (0);
        }
    }
}
