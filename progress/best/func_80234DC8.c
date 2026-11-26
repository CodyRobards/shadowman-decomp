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

s32 func_80234C50(s16, s16);                        /* extern */
M2C_UNK func_80234F44(s32, M2C_UNK *, u16, u16);    /* extern */
extern M2C_UNK D_8005EA70;
extern s32 D_80061978;
extern void *D_80061984;
extern s32 D_80061988;

void func_80234DC8(s16 arg0) {
    f32 temp_ft0;
    f32 temp_ft0f;
    f32 temp_fv1;
    f32 temp_fv1f;
    s16 var_a0;
    s32 temp_s0;
    void *temp_v1;
    void *temp_v1_2;

    if (arg0 < 0) {
        temp_v1 = D_80061978 + (~arg0 * 0x28);
        D_80061984 = temp_v1;
        func_80234F44(temp_v1 + 0x18, &D_8005EA70, M2C_FIELD(temp_v1, u16 *, 0), M2C_FIELD(temp_v1, u16 *, 2));
        return;
    }
    temp_s0 = arg0 * 0x22;
    temp_v1_2 = temp_s0 + D_80061988;
    temp_fv1f = (f32) M2C_FIELD(temp_v1_2, s16 *, 0x1A) - M2C_FIELD(&D_8005EA70, f32 *, 0);
    temp_ft0f = (f32) M2C_FIELD(temp_v1_2, s16 *, 0x1C) - M2C_FIELD(&D_8005EA70, f32 *, 4);
    temp_fv1 = (f32) M2C_FIELD(temp_v1_2, u16 *, 0x20);
    temp_ft0 = (f32) M2C_FIELD(temp_v1_2, s16 *, 0x1E) - M2C_FIELD(&D_8005EA70, f32 *, 8);
    if (!(((temp_fv1 * temp_fv1) + (M2C_FIELD(&D_8005EA70, f32 *, 0xC) * M2C_FIELD(&D_8005EA70, f32 *, 0xC) * *(f32 *)0x2023A0)) < ((temp_fv1f * temp_fv1f) + (temp_ft0f * temp_ft0f) + (temp_ft0 * temp_ft0)))) {
        if (func_80234C50(arg0, arg0) < 0) {
            func_80234DC8(M2C_FIELD((temp_s0 + D_80061988), s16 *, 4));
            var_a0 = M2C_FIELD((temp_s0 + D_80061988), s16 *, 2);
        } else {
            func_80234DC8(M2C_FIELD((temp_s0 + D_80061988), s16 *, 2));
            var_a0 = M2C_FIELD((temp_s0 + D_80061988), s16 *, 4);
        }
        func_80234DC8(var_a0);
    }
}
