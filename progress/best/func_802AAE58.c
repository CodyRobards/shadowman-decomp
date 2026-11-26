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

void *func_80103878(M2C_UNK, M2C_UNK, M2C_UNK);     /* extern */
s32 func_80109918(void *, M2C_UNK, s16);            /* extern */
s32 func_80268AF8(M2C_UNK, void *);                 /* extern */
M2C_UNK func_802A6548(void *, M2C_UNK);             /* extern */
M2C_UNK func_802A7CD4(void *);                      /* extern */
extern s32 D_800458F0;
extern s32 D_80074BB0;

void func_802AAE58(void *arg0) {
    M2C_UNK var_a1;
    f32 temp_fv0;
    u32 var_a0;
    void *temp_v0;
    void *var_v1;

    temp_v0 = func_80103878(0x278, 2, 0);
    M2C_FIELD(arg0, M2C_UNK **, 0xC) = temp_v0;
    if (temp_v0 != NULL) {
        var_a0 = 0;
        var_v1 = temp_v0;
        do {
            M2C_FIELD(var_v1, s32 *, 0x264) = 0;
            var_a0 += 1;
            var_v1 += 4;
        } while (var_a0 < 5U);
        M2C_FIELD(temp_v0, s32 *, 0) = 0;
        M2C_FIELD(temp_v0, s32 *, 4) = 0;
        M2C_FIELD(temp_v0, s8 *, 8) = 0;
        M2C_FIELD(arg0, s32 *, 0x78) = (s32) M2C_FIELD(arg0, s32 *, 0x54);
        M2C_FIELD(arg0, s32 *, 0x7C) = (s32) M2C_FIELD(arg0, s32 *, 0x58);
        M2C_FIELD(arg0, s32 *, 0x80) = (s32) M2C_FIELD(arg0, s32 *, 0x5C);
        M2C_FIELD(arg0, f32 *, 0x28) = (f32) (func_80268AF8(4, temp_v0) / 1000);
        func_802A7CD4(arg0);
        temp_fv0 = (M2C_FIELD(arg0, f32 *, 0x30) * M2C_FIELD(arg0, f32 *, 0x28)) + *(f32 *)0x2164E8;
        M2C_FIELD(arg0, f32 *, 0x30) = temp_fv0;
        M2C_FIELD(arg0, f32 *, 0x2C) = temp_fv0;
        if ((D_800458F0 == 0) || (D_80074BB0 == 0x11) || (D_80074BB0 == 0x12)) {
            if (M2C_FIELD(arg0, f32 *, 0x28) < *(f32 *)0x2164EC) {
                var_a1 = 0x1A;
            } else {
                var_a1 = 0x1B;
            }
            func_802A6548(arg0 + 0x78, var_a1);
            if (M2C_FIELD(arg0, f32 *, 0x28) == *(f32 *)0x2164F0) {
                M2C_FIELD(arg0, s32 *, 0x1C) = func_80109918(arg0 + 0x54, 0x7F, *(s16 *)0x216C00);
            }
        }
        return;
    }
    M2C_FIELD(arg0, f32 *, 0x2C) = 0.0f;
    M2C_FIELD(arg0, f32 *, 0x30) = 0.0f;
}
