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

s32 func_80109918(void *, M2C_UNK, M2C_UNK);        /* extern */
M2C_UNK func_80109A1C(s32);                         /* extern */
M2C_UNK func_80239A3C(f32);                         /* extern */
M2C_UNK func_8026E4E8(void *, M2C_UNK);             /* extern */
extern M2C_UNK D_8002D390;
extern f32 D_80074BC0;

void func_8024C440(void *arg0) {
    f32 sp10;
    s32 sp14;
    f32 sp18;
    f32 sp20;
    f32 sp24;
    f32 sp28;
    M2C_UNK var_a1;
    M2C_UNK var_a2;
    f32 temp_fs0;
    f32 temp_ft1;
    f32 temp_ft1_2;
    f32 temp_ft1f;
    f32 temp_ft1f_2;
    f32 temp_fv0f;
    f32 temp_fv0f_2;
    f32 temp_fv0f_3;
    f32 temp_fv1;
    f32 temp_fv1f;
    s32 temp_v1;
    void *temp_s0;
    void *temp_s1;
    void *var_a0;

    temp_s1 = M2C_FIELD(arg0, M2C_UNK **, 8);
    temp_s0 = M2C_FIELD(temp_s1, M2C_UNK **, 0x6C);
    if ((u32) (M2C_FIELD(temp_s1, u16 *, 0x7A) - 1) < 2U) {
        M2C_FIELD(temp_s0, s32 *, 0) = 1;
        if ((s16) M2C_FIELD(temp_s1, u16 *, 0x7A) != 1) {
            M2C_FIELD(temp_s0, s32 *, 8) = 1;
        } else {
            M2C_FIELD(temp_s0, s32 *, 8) = -1;
        }
        M2C_FIELD(temp_s0, f32 *, 4) = *(f32 *)(f32 *)0x202ED8;
        sp10 = 0.0f;
        sp14 = 0;
        sp18 = -((M2C_FIELD(temp_s0, f32 *, 4) - *(f32 *)0x202EDC) * (f32) M2C_FIELD(temp_s0, s32 *, 8));
        func_80239A3C(M2C_FIELD(temp_s1, f32 *, 0x1C));
        temp_ft1f = M2C_FIELD(&sp10, f32 *, 4);
        temp_ft1 = M2C_FIELD(&sp10, f32 *, 8);
        temp_fv1f = (sp10 * M2C_FIELD(&D_8002D390, f32 *, 0)) + (temp_ft1f * M2C_FIELD(&D_8002D390, f32 *, 4)) + (temp_ft1 * M2C_FIELD(&D_8002D390, f32 *, 8));
        temp_fv0f = (sp10 * M2C_FIELD(&D_8002D390, f32 *, 0xC)) + (temp_ft1f * M2C_FIELD(&D_8002D390, f32 *, 0x10)) + (temp_ft1 * M2C_FIELD(&D_8002D390, f32 *, 0x14));
        sp20 = temp_fv1f;
        sp24 = temp_fv0f;
        sp28 = (sp10 * M2C_FIELD(&D_8002D390, f32 *, 0x18)) + (temp_ft1f * M2C_FIELD(&D_8002D390, f32 *, 0x1C)) + (temp_ft1 * M2C_FIELD(&D_8002D390, f32 *, 0x20));
        M2C_FIELD(temp_s1, f32 *, 0x24) = (f32) (M2C_FIELD(temp_s1, f32 *, 0x24) + temp_fv1f);
        M2C_FIELD(temp_s1, f32 *, 0x28) = (f32) (M2C_FIELD(temp_s1, f32 *, 0x28) + temp_fv0f);
        M2C_FIELD(temp_s1, u16 *, 0x7A) = 0U;
        M2C_FIELD(temp_s1, f32 *, 0x2C) = (f32) (M2C_FIELD(temp_s1, f32 *, 0x2C) + sp28);
    }
    temp_v1 = M2C_FIELD(temp_s0, s32 *, 0);
    if ((u32) (temp_v1 - 2) < 2U) {
        temp_fv0f_2 = M2C_FIELD(temp_s0, f32 *, 4);
        if (*(f32 *)0x202EE0 < temp_fv0f_2) {
            if (temp_v1 == 2) {
                M2C_FIELD(temp_s0, s32 *, 0) = 3;
                if (M2C_FIELD(M2C_FIELD(arg0, M2C_UNK **, 0xC), u8 *, 0x28) == 1) {
                    var_a2 = 0xED;
                } else {
                    var_a2 = 0xF4;
                }
                M2C_FIELD(temp_s0, s32 *, 0x20) = func_80109918(temp_s1 + 0x24, 0x7F, var_a2);
            }
            temp_fv0f_3 = M2C_FIELD(temp_s0, f32 *, 4) + (2.0f * D_80074BC0);
            temp_fs0 = *(f32 *)0x202EE4;
            M2C_FIELD(temp_s0, f32 *, 4) = temp_fv0f_3;
            if (temp_fs0 < temp_fv0f_3) {
                func_80109A1C(M2C_FIELD(temp_s0, s32 *, 0x20));
                M2C_FIELD(temp_s0, s32 *, 0) = 1;
                M2C_FIELD(temp_s0, s32 *, 0x20) = 0;
                M2C_FIELD(temp_s0, f32 *, 4) = temp_fs0;
                if (M2C_FIELD(temp_s0, s32 *, 8) == -1) {
                    var_a0 = temp_s0 + 0xC;
                    var_a1 = 1;
                } else {
                    var_a0 = temp_s0 + 0xC;
                    var_a1 = 2;
                }
                func_8026E4E8(var_a0, var_a1);
            }
            sp10 = 0.0f;
            sp14 = 0;
            sp18 = -((M2C_FIELD(temp_s0, f32 *, 4) - *(f32 *)0x202EE8) * (f32) M2C_FIELD(temp_s0, s32 *, 8));
            func_80239A3C(M2C_FIELD(temp_s1, f32 *, 0x1C));
            temp_ft1f_2 = M2C_FIELD(&sp10, f32 *, 4);
            temp_ft1_2 = M2C_FIELD(&sp10, f32 *, 8);
            temp_fv1 = (sp10 * M2C_FIELD(&D_8002D390, f32 *, 0)) + (temp_ft1f_2 * M2C_FIELD(&D_8002D390, f32 *, 4)) + (temp_ft1_2 * M2C_FIELD(&D_8002D390, f32 *, 8));
            sp20 = temp_fv1;
            sp24 = (sp10 * M2C_FIELD(&D_8002D390, f32 *, 0xC)) + (temp_ft1f_2 * M2C_FIELD(&D_8002D390, f32 *, 0x10)) + (temp_ft1_2 * M2C_FIELD(&D_8002D390, f32 *, 0x14));
            sp28 = (sp10 * M2C_FIELD(&D_8002D390, f32 *, 0x18)) + (temp_ft1f_2 * M2C_FIELD(&D_8002D390, f32 *, 0x1C)) + (temp_ft1_2 * M2C_FIELD(&D_8002D390, f32 *, 0x20));
            M2C_FIELD(temp_s1, f32 *, 0x24) = (f32) (temp_fv1 + M2C_FIELD(temp_s0, f32 *, 0xC));
            M2C_FIELD(temp_s1, f32 *, 0x28) = (f32) (sp24 + M2C_FIELD(temp_s0, f32 *, 0x10));
            M2C_FIELD(temp_s1, f32 *, 0x2C) = (f32) (sp28 + M2C_FIELD(temp_s0, f32 *, 0x14));
            return;
        }
        M2C_FIELD(temp_s0, f32 *, 4) = (f32) (temp_fv0f_2 + D_80074BC0);
    }
}
