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

s32 func_80269224();
s32 func_80269278();
s32 func_80269998();
s32 func_80269A9C();
s32 func_80269BA0();
s32 func_8026A5E8(f32, f32, s32 *, s32 *, s32, s32, s32); /* extern */
extern s32 D_8002C240;
extern u8 D_800756A0[];
extern s32 D_80075AA8;

struct __rows_D_800756A0_200 { struct { char p0[0x3e]; s16 m3e; char p40[0x1c0]; } e[1]; };
s32 func_802690B4(void) {
    f32 temp_fv0;
    f32 temp_fv0f;
    s32 var_v0;

    func_80269224();
    func_80269998();
    func_80269A9C();
    func_80269BA0();
    (((struct __rows_D_800756A0_200 *)D_800756A0)->e[D_8002C240].m3e) = 0;
    if ((*(s32 *)((s8 *)D_80075AA8 + 0x7C)) != 0) {
        if ((*(s32 *)((s8 *)D_80075AA8 + 0x7C)) == (*(s32 *)((s8 *)D_80075AA8 + 0x78))) {
            func_80269278(&D_80075AA8);
        }
    }
    temp_fv0 = (f32) (*(s32 *)((s8 *)D_80075AA8 + 0x68)) * *(f32 *)0x20E1F8;
    temp_fv0f = *(f32 *)0x20E1FC;
    if (temp_fv0f <= temp_fv0) {
        var_v0 = ((s32) (temp_fv0 - temp_fv0f) | 0x80000000) & 0xFF;
    } else {
        var_v0 = (s32) temp_fv0 & 0xFF;
    }
    func_8026A5E8((*(f32 *)((s8 *)D_80075AA8 + 0)), (*(f32 *)((s8 *)D_80075AA8 + 4)), &D_80075AA8, &D_80075AA8, 0x40, 0x40, var_v0);
    return 1;
}
