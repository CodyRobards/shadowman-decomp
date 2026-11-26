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

s32 func_80109318(s16, void *, M2C_UNK);            /* extern */
s32 func_80109918(void *, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK func_80109A1C(s32);                         /* extern */
M2C_UNK func_80109A78(s32, M2C_UNK);                /* extern */
M2C_UNK func_80295544(s32 *, M2C_UNK, M2C_UNK);     /* extern */
extern s32 D_8002D4A8;
extern s32 D_8002D4AC;
extern M2C_UNK D_8002DD94;
extern s32 D_80072C34;
extern s32 D_80074BB0;
extern f32 D_80074BC0;

void func_802528CC(void *arg0) {
    f32 temp_fv0;
    f32 temp_fv0_2;
    f32 temp_fv0_3;
    f32 temp_fv0_4;
    f32 temp_fv0f;
    f32 temp_fv0f_2;
    f32 temp_fv0f_3;
    f32 temp_fv0f_4;
    f32 temp_fv0f_5;
    s16 temp_v1;
    s32 *var_a0;
    s32 temp_v0;
    s32 var_s2;
    u32 temp_v1_2;
    u32 temp_v1_3;
    void *temp_s0;
    void *temp_s1;

    temp_s1 = M2C_FIELD(arg0, M2C_UNK **, 8);
    temp_s0 = M2C_FIELD(temp_s1, M2C_UNK **, 0x6C);
    var_s2 = 1;
    if (D_80074BB0 == 9) {
        var_s2 = 0;
        var_a0 = &D_8002D4A8;
    } else {
        var_a0 = &D_8002D4AC;
    }
    temp_v1 = M2C_FIELD(temp_s1, s16 *, 0x7A);
    switch (temp_v1) {                              /* switch 1; irregular */
        temp_v1_2 = M2C_FIELD(temp_s0, u32 *, 0);
        switch (temp_v1_2) {                        /* switch 2; irregular */
            M2C_FIELD(temp_s0, s32 *, 4) = (s32) M2C_FIELD(temp_s1, s32 *, 0x24);
            M2C_FIELD(temp_s0, f32 *, 8) = (f32) M2C_FIELD(temp_s1, f32 *, 0x28);
            M2C_FIELD(temp_s0, s32 *, 0xC) = (s32) M2C_FIELD(temp_s1, s32 *, 0x2C);
            temp_v0 = *var_a0;
            if (temp_v0 != 0) {
                M2C_FIELD(temp_s1, f32 *, 0x28) = (f32) (M2C_FIELD(temp_s0, f32 *, 8) - ((f32) temp_v0 * *(f32 *)0x20331C));
            }
            M2C_FIELD(temp_s0, u32 *, 0) = 1U;
            M2C_FIELD(temp_s0, f32 *, 0x10) = (f32) M2C_FIELD(temp_s1, f32 *, 0x28);
            return;
            temp_fv0f = M2C_FIELD(temp_s0, f32 *, 8) - ((f32) *var_a0 * *(f32 *)0x203320);
            M2C_FIELD(temp_s0, f32 *, 0x10) = temp_fv0f;
            if (M2C_FIELD(temp_s1, f32 *, 0x28) != temp_fv0f) {
                M2C_FIELD(temp_s0, u32 *, 0) = 2U;
                D_80072C34 = func_80109318(M2C_FIELD(((var_s2 * 8) + &D_8002DD94), s16 *, 2), temp_s1 + 0x24, 1);
                return;
            }
            return;
            temp_fv0 = M2C_FIELD(temp_s1, f32 *, 0x28) - (D_80074BC0 * *(f32 *)0x203324);
            M2C_FIELD(temp_s1, f32 *, 0x28) = temp_fv0;
            temp_fv0f_2 = M2C_FIELD(temp_s0, f32 *, 0x10);
            if (temp_fv0 < temp_fv0f_2) {
                M2C_FIELD(temp_s1, f32 *, 0x28) = temp_fv0f_2;
                M2C_FIELD(temp_s0, u32 *, 0) = 1U;
                func_80109A78(D_80072C34, 1);
                func_80109318(M2C_FIELD(((var_s2 * 8) + &D_8002DD94), s16 *, 6), temp_s1 + 0x24, 0);
                return;
            }
            break;
        }
        break;
        temp_v1_3 = M2C_FIELD(temp_s0, u32 *, 0);
        switch (temp_v1_3) {                        /* switch 3; irregular */
            temp_fv0f_3 = M2C_FIELD(temp_s0, f32 *, 8);
            M2C_FIELD(temp_s0, f32 *, 0x10) = temp_fv0f_3;
            if (M2C_FIELD(temp_s1, f32 *, 0x28) != temp_fv0f_3) {
                M2C_FIELD(temp_s0, u32 *, 0) = 2U;
                M2C_FIELD(temp_s0, s32 *, 0x14) = func_80109918(temp_s1 + 0x24, 0x7F, -1, 2);
                return;
            }
            break;
            temp_fv0_2 = M2C_FIELD(temp_s1, f32 *, 0x28) + (D_80074BC0 * *(f32 *)0x203328);
            M2C_FIELD(temp_s1, f32 *, 0x28) = temp_fv0_2;
            temp_fv0f_4 = M2C_FIELD(temp_s0, f32 *, 0x10);
            if (temp_fv0f_4 < temp_fv0_2) {
                M2C_FIELD(temp_s1, f32 *, 0x28) = temp_fv0f_4;
                M2C_FIELD(temp_s0, u32 *, 0) = 1U;
                func_80295544(var_a0, 1, 2);
                func_80109318(0x1B4, temp_s1 + 0x24, 0);
                func_80109A1C(M2C_FIELD(temp_s0, s32 *, 0x14));
                return;
            }
            break;
            temp_fv0_3 = M2C_FIELD(temp_s1, f32 *, 0x28) - (D_80074BC0 * *(f32 *)0x20332C);
            M2C_FIELD(temp_s1, f32 *, 0x28) = temp_fv0_3;
            temp_fv0f_5 = M2C_FIELD(temp_s0, f32 *, 0x10);
            if (temp_fv0_3 < temp_fv0f_5) {
                M2C_FIELD(temp_s1, f32 *, 0x28) = temp_fv0f_5;
block_39:
                M2C_FIELD(temp_s0, u32 *, 0) = 3U;
            }
            break;
        }
        break;
        M2C_FIELD(temp_s0, u32 *, 0) = 4U;
        M2C_FIELD(temp_s0, f32 *, 0x10) = (f32) (M2C_FIELD(temp_s0, f32 *, 8) - ((f32) *var_a0 * *(f32 *)0x203330));
        M2C_FIELD(temp_s1, s16 *, 0x7A) = 1;
        return;
        temp_fv0_4 = M2C_FIELD(temp_s0, f32 *, 8);
        M2C_FIELD(temp_s0, f32 *, 0x10) = temp_fv0_4;
        M2C_FIELD(temp_s1, f32 *, 0x28) = temp_fv0_4;
        goto block_39;
    }
}
