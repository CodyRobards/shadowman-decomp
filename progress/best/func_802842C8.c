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
extern int D_80033A00;
extern float D_80033A00_4;
extern float D_80033A04;
/* machine draft (m2c) for sn-n64-281 -G8 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */

s32 func_8023E724();
s32 func_802A1CA4(s32 *, s32 *, s32 *, s32, f32, f32, s32); /* extern */
extern char D_80033A10[];
extern char D_80033A1C[];
extern void *D_8006A4FC;
extern s32 D_8007AF84[3];
extern u8 D_8007AFF8[];
extern u8 D_8007B1B0[];
extern char D_8007B1C0[];

void func_802842C8(s32 arg0) {
    f32 temp_f4;
    f32 temp_f5;
    f64 var_f6;
    u16 temp_v0;
    void *temp_v0_2;
    void *temp_v1;
    int temp;
    u8 pad[8];

    temp_v0 = (*(u16 *)((s8 *)(*(void **) D_8007AFF8) + 0x9E)) - 1;
    (*(u16 *)((s8 *)(*(void **) D_8007AFF8) + 0x9E)) = temp_v0;
    temp = temp_v0 << 0x10;
    if (temp <= 0) {
        (*(u16 *)((s8 *)(*(void **) D_8007AFF8) + 0x9E)) = 2U;
        (*(u16 *)((s8 *)(*(void **) D_8007AFF8) + 0x94)) = (u16) (((*(u16 *)((s8 *)(*(void **) D_8007AFF8) + 0x94)) + 1) & 3);
    }
    func_8023E724(D_8007AF84[0], D_80033A00, D_80033A1C, D_8007B1C0);
    temp_v1 = D_80033A00 + 4;
    temp_f5 = (*(f32 *)((s8 *)temp_v1 + 4));
    temp_v0_2 = D_8006A4FC + 0x34;
    temp_f4 = (*(f32 *)((s8 *)temp_v1 + 8));
    (*(f32 *)((s8 *)D_8007B1B0 + 0)) = (f32) ((D_80033A04 * (*(f32 *)((s8 *)D_8006A4FC + 0x34))) + (temp_f5 * (*(f32 *)((s8 *)temp_v0_2 + 4))) + (temp_f4 * (*(f32 *)((s8 *)temp_v0_2 + 8))));
    (*(f32 *)((s8 *)D_8007B1B0 + 4)) = (f32) ((D_80033A04 * (*(f32 *)((s8 *)temp_v0_2 + 0xC))) + (temp_f5 * (*(f32 *)((s8 *)temp_v0_2 + 0x10))) + (temp_f4 * (*(f32 *)((s8 *)temp_v0_2 + 0x14))));
    (*(f32 *)((s8 *)D_8007B1B0 + 8)) = (f32) ((D_80033A04 * (*(f32 *)((s8 *)temp_v0_2 + 0x18))) + (temp_f5 * (*(f32 *)((s8 *)temp_v0_2 + 0x1C))) + (temp_f4 * (*(f32 *)((s8 *)temp_v0_2 + 0x20))));
    var_f6 = (f64) arg0;
    if (arg0 < 0) {
        var_f6 += *(f64 *)0x214D98;
    }
    do { func_802A1CA4(D_8007B1C0, D_8007B1B0, D_80033A10, 0x1B, (f32) var_f6, (*(f32 *)((s8 *)(*(void **) D_8007AFF8) + 0xB0)), 0); } while (0);
}
