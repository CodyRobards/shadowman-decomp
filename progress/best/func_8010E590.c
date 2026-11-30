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

f64 func_8011B910(f64);                             /* extern */
M2C_UNK func_80234B70(f32 *);                       /* extern */
M2C_UNK func_8023E724(void *, s32, void *, f32 *);  /* extern */
M2C_UNK func_802A1A98(f32 *, f32 *, s32 *, s32);    /* extern */
M2C_UNK func_802A5EC4(f32 *, f32 *, void *, M2C_UNK, s32, s32); /* extern */
extern M2C_UNK D_2177EC;
extern void *D_8007AFF8;

void func_8010E590(void *arg0, void *arg1) {
    f32 sp20[3];
    f32 sp30[3];
    s32 sp40[3];
    f32 sp50[3];
    f32 *var_a1;
    f32 temp_f3;
    f32 temp_f4;
    f32 temp_f5;
    void *temp_v0;
    void *temp_v1;

    func_8023E724(M2C_FIELD(D_8007AFF8, M2C_UNK **, 0x10C), M2C_FIELD(arg0, s32 *, 0x18), arg0, sp20);
    temp_f3 = M2C_FIELD(arg0, f32 *, 0xC);
    temp_v0 = (M2C_FIELD(arg0, s32 *, 0x18) << 6) + M2C_FIELD(M2C_FIELD(D_8007AFF8, M2C_UNK **, 0x10C), s32 *, 0x40);
    temp_v1 = arg0 + 0xC;
    temp_f4 = M2C_FIELD(temp_v1, f32 *, 4);
    temp_f5 = M2C_FIELD(temp_v1, f32 *, 8);
    sp30[1] = (temp_f3 * M2C_FIELD(temp_v0, f32 *, 0xC)) + (temp_f4 * M2C_FIELD(temp_v0, f32 *, 0x10)) + (temp_f5 * M2C_FIELD(temp_v0, f32 *, 0x14));
    sp30[2] = (temp_f3 * M2C_FIELD(temp_v0, f32 *, 0x18)) + (temp_f4 * M2C_FIELD(temp_v0, f32 *, 0x1C)) + (temp_f5 * M2C_FIELD(temp_v0, f32 *, 0x20));
    sp50[0] = M2C_FIELD(arg1, f32 *, 0) - sp20[0];
    sp50[1] = M2C_FIELD(arg1, f32 *, 4) - sp20[1];
    sp30[0] = (temp_f3 * M2C_FIELD(temp_v0, f32 *, 0)) + (temp_f4 * M2C_FIELD(temp_v0, f32 *, 4)) + (temp_f5 * M2C_FIELD(temp_v0, f32 *, 8));
    sp50[2] = M2C_FIELD(arg1, f32 *, 8) - sp20[2];
    func_80234B70(sp50);
    if ((f64) (f32) func_8011B910((f64) (M2C_FIELD(arg0, f32 *, 0x1C) * *(f32 *)0x1020D0)) <= fabs((f64) ((sp50[0] * sp30[0]) + (sp50[1] * sp30[1]) + (sp50[2] * sp30[2])))) {
        var_a1 = sp50;
      func_802A5EC4(sp20, var_a1, (M2C_FIELD(arg0, s32 *, 0x20) << 5) + &D_2177EC, 0, 1, (s32) M2C_FIELD(D_8007AFF8, u8 *, 0x40));
    } else {
        var_a1 = sp30;
      func_802A5EC4(sp20, var_a1, (M2C_FIELD(arg0, s32 *, 0x20) << 5) + &D_2177EC, 0, 1, (s32) M2C_FIELD(D_8007AFF8, u8 *, 0x40));
    }
    sp40[0] = 0;
    sp40[2] = 0;
    sp40[1] = M2C_FIELD(arg0, f32 *, 0x24);
    if (M2C_FIELD(arg0, s32 *, 0x28) != -1) {
        if (!(*(f32 *)0x1020D4 <= M2C_FIELD(arg0, f32 *, 0x34))) {

        }
        func_802A1A98(sp20, sp30, sp40, M2C_FIELD(arg0, s32 *, 0x28));
    }
}
