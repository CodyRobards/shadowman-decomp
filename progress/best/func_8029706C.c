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

extern M2C_UNK D_80036B84;
extern M2C_UNK D_80036B90;
extern s32 D_80072BC8;
extern s32 D_80072BCC;
extern M2C_UNK D_80075518;

void func_8029706C(s32 arg0, void *arg1) {
    M2C_UNK *var_a2;
    M2C_UNK *var_v1;
    f32 temp_ft0;
    f32 temp_ft0f;
    f32 temp_fv1f;
    f32 temp_fv1f_2;
    s32 temp_a0;
    s32 var_a0;
    void *temp_v0;

    if (arg0 == 1) {
        var_a2 = &D_80036B90;
        var_a0 = D_80072BCC;
        var_v1 = &D_80075518;
    } else {
        var_a2 = &D_80036B84;
        var_a0 = D_80072BC8;
        var_v1 = &D_80075518;
    }
    arg0 = var_a0 << 6;
    temp_fv1f = M2C_FIELD(var_a2, f32 *, 0);
    temp_v0 = arg0 + M2C_FIELD(var_v1, s32 *, 0x40);
    temp_ft0f = M2C_FIELD(var_a2, f32 *, 4);
    temp_ft0 = M2C_FIELD(var_a2, f32 *, 8);
    M2C_FIELD(arg1, f32 *, 0) = (f32) ((temp_fv1f * M2C_FIELD(temp_v0, f32 *, 0)) + (temp_ft0f * M2C_FIELD(temp_v0, f32 *, 4)) + (temp_ft0 * M2C_FIELD(temp_v0, f32 *, 8)));
    M2C_FIELD(arg1, f32 *, 4) = (f32) ((temp_fv1f * M2C_FIELD(temp_v0, f32 *, 0xC)) + (temp_ft0f * M2C_FIELD(temp_v0, f32 *, 0x10)) + (temp_ft0 * M2C_FIELD(temp_v0, f32 *, 0x14)));
    temp_fv1f_2 = (temp_fv1f * M2C_FIELD(temp_v0, f32 *, 0x18)) + (temp_ft0f * M2C_FIELD(temp_v0, f32 *, 0x1C)) + (temp_ft0 * M2C_FIELD(temp_v0, f32 *, 0x20));
    M2C_FIELD(arg1, f32 *, 8) = temp_fv1f_2;
    M2C_FIELD(arg1, f32 *, 0) += M2C_FIELD((arg0 + M2C_FIELD(var_v1, s32 *, 0x40)), f32 *, 0x24);
    M2C_FIELD(arg1, f32 *, 4) += M2C_FIELD((arg0 + M2C_FIELD(var_v1, s32 *, 0x40)), f32 *, 0x28);
    M2C_FIELD(arg1, f32 *, 8) += M2C_FIELD((arg0 + M2C_FIELD(var_v1, s32 *, 0x40)), f32 *, 0x2C);
}
