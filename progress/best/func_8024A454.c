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

M2C_UNK func_80109318(M2C_UNK, void *, M2C_UNK);    /* extern */
f32 func_80113BE0(f32, s32);                        /* extern */
extern M2C_UNK D_8002DC50;
extern s32 D_80052768;

void func_8024A454(void *arg0) {
    f32 temp_fs0;
    f32 var_fv0;
    f32 var_fv0f;
    s16 temp_v1;
    s32 var_v0;
    void *temp_s0;
    void *temp_s1;

    temp_s1 = M2C_FIELD(arg0, M2C_UNK **, 8);
    temp_s0 = M2C_FIELD(temp_s1, M2C_UNK **, 0x6C);
    if (M2C_FIELD(temp_s0, s32 *, 0) == 0) {
        M2C_FIELD(temp_s0, f32 *, 4) = (f32) M2C_FIELD(temp_s1, f32 *, 0x18);
        M2C_FIELD(temp_s0, f32 *, 8) = (f32) M2C_FIELD(temp_s1, f32 *, 0x1C);
        M2C_FIELD(temp_s0, s32 *, 0) = 1;
        M2C_FIELD(temp_s0, f32 *, 0xC) = (f32) M2C_FIELD(temp_s1, f32 *, 0x20);
    }
    temp_v1 = M2C_FIELD(temp_s1, s16 *, 0x7A);
    if (temp_v1 == 0) {
        var_fv0 = func_80113BE0(((f32) ((s32) D_80052768 % 450) / (f32) 0x1C2) * *(f32 *)0x202E10, 0x1C2);
        var_fv0f = M2C_FIELD(&D_8002DC50, f32 *, 4);
    } else {
        var_fv0 = func_80113BE0(((f32) ((s32) (D_80052768 + temp_v1) % 450) / (f32) 0x1C2) * *(f32 *)0x202E14, 0x1C2);
        var_fv0f = (f32) M2C_FIELD(temp_s1, s16 *, 0x7A);
    }
    temp_fs0 = M2C_FIELD(temp_s0, f32 *, 8) + (var_fv0 * var_fv0f);
    if (M2C_FIELD(temp_s1, f32 *, 0x1C) < temp_fs0) {
        var_v0 = 1;
        if (M2C_FIELD(temp_s0, s32 *, 0x10) == -1) {
            func_80109318(0x18E, temp_s1 + 0x24, 0);
            var_v0 = 1;
        }
    } else {
        var_v0 = -1;
        if (M2C_FIELD(temp_s0, s32 *, 0x10) == 1) {
            func_80109318(0x18E, temp_s1 + 0x24, 0);
            var_v0 = -1;
        }
    }
    M2C_FIELD(temp_s0, s32 *, 0x10) = var_v0;
    M2C_FIELD(temp_s1, f32 *, 0x1C) = temp_fs0;
}
