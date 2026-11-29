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
void func_8023A0DC(f32, f32, f32, void *, void *); /* extern */
s32 func_802A1A98(f32 *, s32 *, s32 *, s32, f32, f32, s32); /* extern */
s32 func_802A5EC4(f32 *, f32 *, s32 *, s32, s32, s32); /* extern */
extern s32 D_217AEC;
extern void *D_8006A4FC;
extern s32 D_80075568;
extern void *D_8007AFF8;

/* Warning: Gap in callee-saved word stack region.
 * Saved: [0x60, 0x64, 0x68, 0x78, 0x7c], gap at: 0x6c. */
void func_80289890(void) {
    s32 *hoist_D_80075568;
    f32 sp20[3];
    s32 sp30[3];
    s32 sp40[3];
    f32 sp50[3];
    f32 temp_fs0;
    f32 temp_fs0_2;
    f32 temp_fs0f;
    f32 temp_fv1f;
    s32 temp_v1;

    temp_fs0f = *(f32 *)0x2151A4;
    sp40[1] = (*(f32 *)((s8 *)D_8006A4FC + 0x1C)) - temp_fs0f;
    sp40[2] = 0;
    sp40[0] = 0;
    func_8023A0DC(sp40[0], sp40[0], 110.0f, sp20, D_8006A4FC + 0x34);
    sp20[0] += (*(f32 *)((s8 *)D_8006A4FC + 0x24));
    sp20[1] += (*(f32 *)((s8 *)D_8006A4FC + 0x28)) + temp_fs0f;
    
    sp30[0] = sp40[0];
    sp30[1] = sp40[0];
    sp30[2] = sp40[0];
    sp20[2] += (*(f32 *)((s8 *)D_8006A4FC + 0x2C));
    do { func_802A1A98(sp20, sp30, sp40, 0x14, (*(f32 *)0x2151A8), (*(f32 *)0x2151A8), 0); } while (0);
    temp_fs0 = (f32) ((func_80113AD0() % 60) + 1);
    do { temp_v1 = func_80113AD0() % 60; } while (0);
    hoist_D_80075568 = &D_80075568;
    temp_fv1f = *(f32 *)0x2151AC;
    temp_fs0_2 = temp_fs0 - temp_fv1f;
    sp50[0] = ((*(f32 *)((s8 *)hoist_D_80075568 + 0x24)) - (*(f32 *)((s8 *)D_8006A4FC + 0x24))) + temp_fs0_2;
    sp50[1] = (((*(f32 *)((s8 *)hoist_D_80075568 + 0x28)) - (*(f32 *)((s8 *)D_8006A4FC + 0x28))) - *(f32 *)0x2151B0) + ((f32) (temp_v1 + 1) - temp_fv1f);
    sp50[2] = ((*(f32 *)((s8 *)hoist_D_80075568 + 0x2C)) - (*(f32 *)((s8 *)D_8006A4FC + 0x2C))) - temp_fs0_2;
    func_802A5EC4(sp20, sp50, &D_217AEC, 0, 1, (s32) (*(u8 *)((s8 *)D_8007AFF8 + 0x40)));
}
