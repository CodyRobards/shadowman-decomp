/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */
#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

s32 func_80113AD0();                                /* extern */
f32 func_8022EC3C();                        /* extern */
M2C_UNK func_8025B6C0();                      /* extern */
M2C_UNK func_802A1140(void *, f32 *, M2C_UNK, M2C_UNK, f32, s32, f32, s32, s32, s32, s32); /* extern */
extern M2C_UNK D_2030A4;
extern s32 D_80074BF4;

void func_8024E640(void *arg0) {
    f32 sp30;
    s32 sp34;
    s32 sp38;
    f32 sp40;
    f32 sp44;
    f32 sp48;
    f32 sp4C;
    f32 sp50;
    f32 sp54;
    f32 temp_fs0;
    f32 temp_ft0;
    f32 temp_ft0f;
    s32 temp_ret;
    void *temp_s0;
    void *temp_v0;

    if (D_80074BF4 == 1) {
        func_8025B6C0();
        return;
    }
    sp30 = M2C_FIELD(&D_2030A4, f32 *, 0);
    sp34 = M2C_FIELD(&D_2030A4, s32 *, 4);
    sp38 = M2C_FIELD(&D_2030A4, s32 *, 8);
    func_8025B6C0(arg0);
    temp_s0 = M2C_FIELD(arg0, M2C_UNK **, 8);
    temp_ft0f = M2C_FIELD(&sp30, f32 *, 4);
    temp_v0 = temp_s0 + 0x34;
    temp_ft0 = M2C_FIELD(&sp30, f32 *, 8);
    sp40 = (sp30 * M2C_FIELD(temp_s0, f32 *, 0x34)) + (temp_ft0f * M2C_FIELD(temp_v0, f32 *, 4)) + (temp_ft0 * M2C_FIELD(temp_v0, f32 *, 8));
    sp44 = (sp30 * M2C_FIELD(temp_v0, f32 *, 0xC)) + (temp_ft0f * M2C_FIELD(temp_v0, f32 *, 0x10)) + (temp_ft0 * M2C_FIELD(temp_v0, f32 *, 0x14));
    sp48 = (sp30 * M2C_FIELD(temp_v0, f32 *, 0x18)) + (temp_ft0f * M2C_FIELD(temp_v0, f32 *, 0x1C)) + (temp_ft0 * M2C_FIELD(temp_v0, f32 *, 0x20));
    temp_ret = func_80113AD0();
    if ((temp_ret % 10) >= 6) {
        temp_fs0 = *(f32 *)0x2030B0;
        sp4C = sp40 * func_8022EC3C(temp_fs0, temp_ret / 10);
        sp50 = sp44 * func_8022EC3C(temp_fs0);
        sp54 = sp48 * func_8022EC3C(temp_fs0);
        func_802A1140(temp_s0 + 0x24, &sp4C, 0x3F7AE148, 0x41800000, *(f32 *)0x2030B4, 0x1C, (f32) (func_80113AD0() % 3), 0xB4, 0xA, 5, 2);
    }
}
