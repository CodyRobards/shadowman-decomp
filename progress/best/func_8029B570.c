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
/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */

s32 func_8021E990(f32, f32, u8, u8, s32, f32, f32, f32, s32, s32, s32, s32, s32); /* extern */
s32 func_80296698();
s32 func_80296738();
s32 func_802973F4(s32, f32);
extern s32 D_8002C1B0;
extern s32 D_800619F0;
extern s32 D_8007DB78;

void func_8029B570(void *arg0) {
    f32 temp_fv0;
    s32 temp_s1;
    s32 temp_v0;

    func_802973F4(arg0, 0.4f);
    (*(f32 *)((s8 *)arg0 + 0x4C)) = (f32) (((*(f32 *)((s8 *)arg0 + 0x54)) / (*(f32 *)((s8 *)arg0 + 0x50))) * *(f32 *)0x215B84);
    do { (*(f32 *)((s8 *)arg0 + 0x1C)) = (f32) ((*(f32 *)((s8 *)arg0 + 0x1C)) - ((*(f32 *)((s8 *)D_8007DB78 + 0x14)) * *(f32 *)0x215B80)); } while (0);
    temp_fv0 = (*(f32 *)((s8 *)arg0 + 0x54)) - (*(f32 *)((s8 *)D_8007DB78 + 0x14));
    (*(f32 *)((s8 *)arg0 + 0x54)) = temp_fv0;
    if (temp_fv0 <= 0.0f) {
        (*(f32 *)((s8 *)arg0 + 0x54)) = 0.0f;
    }
    temp_v0 = func_80296738((*(s32 *)((s8 *)arg0 + 0x6C)));
    D_8002C1B0 = temp_v0;
    if (temp_v0 != 0) {
        (void)&temp_s1;
        temp_s1 = (s32) (*(f32 *)((s8 *)arg0 + 0x58));
        if (temp_s1 >= func_80296698((*(s32 *)((s8 *)arg0 + 0x6C)))) {
            (*(f32 *)((s8 *)arg0 + 0x54)) = 0.0f;
            return;
        }
        if (D_8002C1B0 != 0) {
            do { func_8021E990((*(f32 *)((s8 *)arg0 + 0)), (*(f32 *)((s8 *)arg0 + 4)), (*(u8 *)((s8 *)D_800619F0 + 0)), (*(u8 *)((s8 *)D_800619F0 + 1)), (*(s32 *)((s8 *)arg0 + 8)), (*(f32 *)((s8 *)arg0 + 0x4C)), (*(f32 *)((s8 *)arg0 + 0x4C)), *(f32 *)0x215B88, (s32) (*(u8 *)((s8 *)D_800619F0 + 0)), (s32) (*(u8 *)((s8 *)D_800619F0 + 1)), (s32) (*(u8 *)((s8 *)D_800619F0 + 2)), (s32) (*(u8 *)((s8 *)D_800619F0 + 3)), D_8002C1B0 + (temp_s1 * 0x10)); } while (0);
        }
    }
}
