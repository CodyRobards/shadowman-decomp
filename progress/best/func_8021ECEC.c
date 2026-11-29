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

void *func_8021ECEC(void *arg0, void *arg1, f32 arg2, f32 arg3) {
    f32 temp_ft0f;
    f32 temp_ft1;
    f32 temp_ft3;
    f32 temp_ft3f;
    f32 temp_fv0;
    f32 temp_fv0_2;
    f32 temp_fv0_3;
    f32 temp_fv0_4;
    f32 temp_fv0_5;
    f32 temp_fv0_6;
    f32 temp_fv0f;
    f32 temp_fv0f_2;
    f32 temp_fv0f_3;
    f32 temp_fv0f_4;
    f32 var_ft0;
    f32 var_ft2f;
    f32 var_fv0;
    f32 var_fv0_2;
    f32 var_fv1;
    f32 var_fv1f;
    s16 temp_a0;
    s16 temp_v0;
    s16 temp_v0_2;
    s16 temp_v1;
    s32 temp_v1_2;
    s32 temp_v1_3;
    s32 var_v0;
    s32 var_v0_2;
    s32 var_v0_3;
    s32 var_v0_4;
    s32 var_v1;
    s32 var_v1_2;
    s32 var_v1_3;
    s32 var_v1_4;
    void *temp_t0;
    void *temp_t0_2;
    void *temp_t0_3;
    void *temp_t0_4;
    void *temp_t0_5;

    temp_v0 = M2C_FIELD(arg0, s16 *, 4);
    var_ft0 = 0.0f;
    temp_v1 = M2C_FIELD(arg0, s16 *, 6);
    temp_a0 = M2C_FIELD(arg0, s16 *, 0xA);
    var_fv1 = (f32) temp_v0;
    var_fv1f = (f32) temp_v1;
    temp_ft0f = (f32) (temp_v0 + temp_a0);
    temp_v0_2 = M2C_FIELD(arg0, s16 *, 0xC);
    temp_ft1 = (f32) (temp_v1 + temp_v0_2);
    var_ft2f = 0.0f;
    temp_ft3 = arg2 / (temp_ft0f - var_fv1);
    temp_ft3f = arg3 / (temp_ft1 - var_fv1f);
    if (var_fv1 < 0.0f) {
        temp_fv0 = -var_fv1;
        var_fv1 = 0.0f;
        var_ft2f = arg2 * (temp_fv0 / (f32) temp_a0);
    }
    if (var_fv1f < 0.0f) {
        temp_fv0_2 = -var_fv1f;
        var_fv1f = 0.0f;
        var_ft0 = arg3 * (temp_fv0_2 / (f32) temp_v0_2);
    }
    temp_t0_2 = arg1 + 8;
    temp_t0_3 = temp_t0_2 + 8;
    temp_t0_4 = temp_t0_3 + 8;
    M2C_FIELD(arg1, s32 *, 0) = 0xFA000000;
    var_fv0 = *(f32 *)0x200080;
    M2C_FIELD(arg1, s32 *, 4) = (s32) ((M2C_FIELD(arg0, u8 *, 0xE) << 0x18) | (M2C_FIELD(arg0, u8 *, 0xF) << 0x10) | (M2C_FIELD(arg0, u8 *, 0x10) << 8) | M2C_FIELD(arg0, u8 *, 0x11));
    M2C_FIELD(arg1, s32 *, 8) = 0xEE000000;
    M2C_FIELD(temp_t0_2, s32 *, 4) = (s32) (M2C_FIELD(arg0, u16 *, 8) << 0x10);
    if (!(var_fv0 <= temp_ft0f)) {
        var_v0 = (s32) temp_ft0f & 0xFFF;
    } else {
        temp_v1_2 = (s32) (temp_ft0f - var_fv0) | 0x80000000;
        var_fv0 = *(f32 *)0x200084;
        var_v0 = temp_v1_2 & 0xFFF;
    }
    if (!(var_fv0 <= temp_ft1)) {
        var_v0_2 = (s32) temp_ft1 & 0xFFF;
    } else {
        var_v0_2 = ((s32) (temp_ft1 - var_fv0) | 0x80000000) & 0xFFF;
    }
    var_fv0_2 = *(f32 *)0x200088;
    M2C_FIELD(temp_t0_2, s32 *, 8) = (s32) ((var_v0 << 0xC) | (var_v0_2 | 0xE4000000));
    if (!(var_fv0_2 <= var_fv1)) {
        var_v0_3 = (s32) var_fv1 & 0xFFF;
    } else {
        temp_v1_3 = (s32) (var_fv1 - var_fv0_2) | 0x80000000;
        var_fv0_2 = *(f32 *)0x20008C;
        var_v0_3 = temp_v1_3 & 0xFFF;
    }
    if (!(var_fv0_2 <= var_fv1f)) {
        var_v1 = (s32) var_fv1f;
    } else {
        var_v1 = (s32) (var_fv1f - var_fv0_2) | 0x80000000;
    }
    temp_t0_5 = temp_t0_4 + 8;
    temp_fv0f = *(f32 *)0x200094;
    temp_fv0_3 = var_ft2f * *(f32 *)0x200090;
    M2C_FIELD(temp_t0_3, s32 *, 4) = (s32) ((var_v0_3 << 0xC) | (var_v1 & 0xFFF));
    *(s32 *)temp_t0_4 = 0xE1000000;
    if (!(temp_fv0f <= temp_fv0_3)) {
        var_v1_2 = (s32) temp_fv0_3;
    } else {
        var_v1_2 = (s32) (temp_fv0_3 - temp_fv0f) | 0x80000000;
    }
    temp_fv0_4 = var_ft0 * *(f32 *)0x200098;
    temp_fv0f_2 = *(f32 *)0x20009C;
    if (!(temp_fv0f_2 <= temp_fv0_4)) {
        var_v1_3 = (s32) temp_fv0_4;
    } else {
        var_v1_3 = (s32) (temp_fv0_4 - temp_fv0f_2) | 0x80000000;
    }
    temp_t0 = temp_t0_5 + 8;
    temp_fv0f_3 = *(f32 *)0x2000A4;
    temp_fv0_5 = temp_ft3 * *(f32 *)0x2000A0;
    M2C_FIELD(temp_t0_4, s32 *, 4) = (s32) ((var_v1_2 << 0x10) | (var_v1_3 & 0xFFFF));
    M2C_FIELD(temp_t0_5, s32 *, 0) = 0xF1000000;
    if (!(temp_fv0f_3 <= temp_fv0_5)) {
        var_v1_4 = (s32) temp_fv0_5;
    } else {
        var_v1_4 = (s32) (temp_fv0_5 - temp_fv0f_3) | 0x80000000;
    }
    temp_fv0_6 = temp_ft3f * *(f32 *)0x2000A8;
    temp_fv0f_4 = *(f32 *)0x2000AC;
    if (!(temp_fv0f_4 <= temp_fv0_6)) {
        var_v0_4 = (s32) temp_fv0_6 & 0xFFFF;
    } else {
        var_v0_4 = ((s32) (temp_fv0_6 - temp_fv0f_4) | 0x80000000) & 0xFFFF;
    }
    M2C_FIELD(temp_t0_5, s32 *, 4) = (s32) ((var_v1_4 << 0x10) | var_v0_4);
    M2C_FIELD(temp_t0_5, s32 *, 8) = 0xE0000000;
    M2C_FIELD(temp_t0, s32 *, 4) = 0;
    return temp_t0 + 8;
}
