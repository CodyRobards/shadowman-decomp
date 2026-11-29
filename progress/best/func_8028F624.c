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
/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64 -ffast-math -fno-schedule-insns, tried by autopilot */

s32 func_802403D4();
extern s8 D_212078;
extern void *D_8006A4FC;
extern s32 D_8006A510;
extern void *D_8007AFF8;

typedef struct { unsigned char pad[220]; int value; } __repair_field_DC;
void func_8028F624(s32 arg0, f32 arg1, s32 arg2) {
    s8 *__base_D_212078;
    s32 sp10[3];
    s32 sp20[4];
    s32 temp_a3;

    temp_a3 = (*(s32 *)((s8 *)D_8006A4FC + 0x24));
    sp10[1] = (*(f32 *)((s8 *)D_8006A4FC + 0x28));
    sp10[2] = (*(s32 *)((s8 *)D_8006A4FC + 0x2C));
    sp10[0] = temp_a3;
    sp20[1] = sp10[0];
    __base_D_212078 = &D_212078;
    sp10[1] += (*(f32 *)((s8 *)(((*(u8 *)((s8 *)D_8007AFF8 + 0x40)) * 0x6C) + __base_D_212078) + 0x38));
    sp20[3] = sp10[2];
    sp20[2] = arg1 - *(f32 *)0x2155F4;
    func_802403D4(sp10);
    if ((*(s32 *)((s8 *)D_8006A510 + 0x78)) != 0) {
        (((__repair_field_DC *)D_8007AFF8)->value) = (s32) ((*(s32 *)((s8 *)(*(s32 **)((s8 *)D_8006A510 + 0x8C)) + 0x1C)) + ((*(u16 *)((s8 *)(*(s32 **)((s8 *)D_8006A510 + 0x90)) + 8)) * 0x10));
        (*(f32 *)((s8 *)D_8007AFF8 + 0xD8)) = (f32) (*(f32 *)((s8 *)D_8006A510 + 0x84));
        (*(s16 *)((s8 *)D_8007AFF8 + 0xE0)) = (s16) (*(u8 *)((s8 *)(*(s32 **)((s8 *)D_8006A510 + 0x90)) + 2));
        (*(f32 *)((s8 *)D_8006A4FC + 0x28)) = (f32) ((*(f32 *)((s8 *)D_8006A510 + 0x84)) - (*(f32 *)((s8 *)(((*(u8 *)((s8 *)D_8007AFF8 + 0x40)) * 0x6C) + __base_D_212078) + 0x30)));
        return;
    }
    (((__repair_field_DC *)D_8007AFF8)->value) = 0;
    (*(f32 *)((s8 *)D_8007AFF8 + 0xD8)) = *(f32 *)(f32 *)0x2155F8;
}
