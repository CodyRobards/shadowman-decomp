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
/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */

s32 func_8023DF7C();
s32 func_802401D0();
f32 func_802BAAF8();
s32 func_802C77B4();
s32 func_802C7A50();
s32 func_802C7FF4();
f32 func_802C880C();
s32 func_802C9C58();
f32 func_802C9F60();
f32 func_802CA1E4();
f32 func_802CA45C();
f32 func_802CA6E0();
f32 func_802CB0EC();
extern s32 D_8002D420;
extern s32 D_8002DBD0;
extern s32 D_800458C8;
extern s32 D_80052770;
extern s32 D_80061A10;
extern s32 D_8006A510;
extern s32 D_8006A588;
extern s32 D_8006A5B4;
extern s32 D_80075518;
extern s32 D_80075568;
extern s32 D_8007558C;
extern s32 D_80075598;

void func_802CB1D8(void) {
    f32 sp18[3];
    f32 sp28[3];
    s32 sp38[3];
    f32 sp48[3];
    s32 *temp_s0_2;
    s32 *var_a0;
    s32 *var_v1;
    s32 var_a2;
    s32 var_a2_2;
    s32 var_a2_3;
    s32 var_a2_4;
    f32 temp_fs0;
    f32 temp_fs0_2;
    f32 temp_ft0;
    f32 temp_ft1;
    f32 temp_ft1f;
    f32 temp_fv0;
    f32 temp_fv0_2;
    f32 temp_fv0f;
    f32 temp_fv0f_2;
    f32 temp_fv1;
    f32 temp_fv1_2;
    f32 temp_fv1_3;
    f32 temp_fv1f;
    s32 *var_v0_2;
    s32 temp_v0;
    s32 var_s1;
    s32 var_s2;
    s32 var_v0;
    void *temp_s0;
    void *temp_v0_2;
    void *temp_v0_3;
    u8 temp;

    var_s1 = (s32) func_802C9F60(&D_8007558C);
    var_s2 = (s32) func_802CA1E4(&D_8007558C);
    var_a2_2 = (*(s32 *)((s8 *)D_80052770 + 4)); temp_v0 = D_800458C8 + var_a2_2;
    D_800458C8 = temp_v0;
    if ((temp_v0 >= 0x3D) && (temp_ft1f = *(f32 *)0x218684, temp_v0_2 = D_8007558C + 0x10, sp18[0] = 0.0f, sp18[1] = temp_ft1f, sp18[2] = *(s32 *)0x218688, temp_fv1 = (*(f32 *)((s8 *)sp18 + 4)), temp_ft1 = (*(f32 *)((s8 *)sp18 + 8)), temp_ft0 = (temp_fv1 * (*(f32 *)((s8 *)temp_v0_2 + 4))) + (temp_ft1 * (*(f32 *)((s8 *)temp_v0_2 + 8))), temp_fv0f = (temp_fv1 * (*(f32 *)((s8 *)temp_v0_2 + 0x10))) + (temp_ft1 * (*(f32 *)((s8 *)temp_v0_2 + 0x14))), temp_s0 = &D_8007558C - 0x24, temp_fv1_2 = (temp_fv1 * (*(f32 *)((s8 *)temp_v0_2 + 0x1C))) + (temp_ft1 * (*(f32 *)((s8 *)temp_v0_2 + 0x20))), sp28[0] = temp_ft0, sp28[1] = temp_fv0f, sp28[2] = temp_fv1_2, temp_fs0 = sp18[0], sp28[0] = temp_ft0 + (*(f32 *)((s8 *)temp_s0 + 0x24)), sp28[1] = temp_fv0f + (*(f32 *)((s8 *)temp_s0 + 0x28)), sp28[2] = temp_fv1_2 + (*(f32 *)((s8 *)temp_s0 + 0x2C)), sp18[0] = (*(f32 *)((s8 *)D_8007558C + 0)), sp18[1] = (*(f32 *)((s8 *)D_8007558C + 4)), sp18[2] = (*(s32 *)((s8 *)D_8007558C + 8)), D_800458C8 = 0, sp18[1] += temp_ft1f, temp_fv0 = func_802BAAF8(sp18, sp28, 0x3F800000), D_80061A10 = (*(s32 *)((s8 *)D_8006A510 + 0x8C)), ((*(s32 *)((s8 *)D_8006A510 + 0x90)) != 0)) && temp_fv0 != temp_fs0) {
        (*(f32 *)((s8 *)temp_s0 + 0x1C)) = func_802C880C((*(s32 *)((s8 *)D_8006A510 + 0x90)));
        var_v1 = &D_8002DBD0;
    } else {
        var_v1 = &D_8002DBD0;
    }
    if ((*(s32 *)((s8 *)var_v1 + 8)) != 0) {
        var_s1 = 0;
    }
    if ((*(s32 *)((s8 *)var_v1 + 0x18)) != 0) {
        var_s2 = 0;
    }
    if ((*(s16 *)((s8 *)D_80075518 + 4)) == 0x1A) {
        if (var_s1 == 0) {
            func_8023DF7C(&D_80075568, &D_80075518, 0x3F, 0xA, 0x46, 2);
        }
        if (var_s2 == 0) {
            var_a2 = 0x3E;
            var_v0 = 0x46;
            func_8023DF7C(&D_80075568, &D_80075518, var_a2, 0xA, var_v0, 2);
        }
    } else if ((*(s16 *)((s8 *)D_80075518 + 4)) == 0x3E) {
        if (var_s2 != 0) {
            if (var_s1 != 0) {
                func_8023DF7C(&D_80075568, &D_80075518, 0xA4, 0xA, 0x14, 2);
                goto block_20;
            }
            goto block_21;
        }
block_20:
        if (var_s1 == 0) {
block_21:
            if (func_802CB0EC() != 0.0f) {
                var_a2 = 0x40;
                (*(f32 *)((s8 *)(*(s32 **)((s8 *)D_80075518 + 0x30)) + 0x410)) = *(f32 *)(f32 *)0x21868C;
                var_v0 = 0x14;
            } else {
block_29:
                var_a2 = 0x12;
                (*(f32 *)((s8 *)(*(s32 **)((s8 *)D_80075518 + 0x30)) + 0x410)) = *(f32 *)(f32 *)0x218694;
                var_v0 = 0x28;
            }
            func_8023DF7C(&D_80075568, &D_80075518, var_a2, 0xA, var_v0, 2);
        }
    } else {
        if ((*(s16 *)((s8 *)D_80075518 + 4)) == 0x3F) {
            if (var_s2 != 0) {
                if (var_s1 != 0) {
                    var_a2 = 0xA5;
                    (*(f32 *)((s8 *)(*(s32 **)((s8 *)D_80075518 + 0x30)) + 0x410)) = *(f32 *)(f32 *)0x218690;
                    var_v0 = 0x14;
                    func_8023DF7C(&D_80075568, &D_80075518, var_a2, 0xA, var_v0, 2);
                }
            } else {
                goto block_29;
            }
        }
    }
    func_802C77B4();
    if ((var_s1 != 0) || (var_s2 != 0)) {
        if (func_802C9C58() == 0) {
            goto block_35;
        }
    } else {
block_35:
        (*(f32 *)((s8 *)(*(s32 **)((s8 *)D_80075518 + 0x30)) + 0x410)) = *(f32 *)(f32 *)0x218698;
        func_8023DF7C(&D_80075568, &D_80075518, 0x12, 0xA, 0x28, 2);
    }
    if (D_8002D420 & 2) {
        temp_fs0_2 = *(f32 *)0x21869C;
        (*(f32 *)((s8 *)(*(s32 **)((s8 *)D_80075518 + 0x30)) + 0x410)) = temp_fs0_2;
        if (func_802CB0EC() != 0.0f) {
            if ((*(s16 *)((s8 *)D_80075518 + 4)) == 0x3E) {
                var_a2_2 = 0x40;
              func_8023DF7C(&D_80075568, &D_80075518, var_a2_2, 0xA, 0, 2);
            } else if ((*(s16 *)((s8 *)D_80075518 + 4)) == 0x3F) {
                var_a2_2 = 0x4A;
              func_8023DF7C(&D_80075568, &D_80075518, var_a2_2, 0xA, 0, 2);
            } else {
                var_a2_2 = 0x49;
              func_8023DF7C(&D_80075568, &D_80075518, var_a2_2, 0xA, 0, 2);
            }
            var_v0_2 = (s32 *)0x80030000;
        } else {
            (*(f32 *)((s8 *)(*(s32 **)((s8 *)D_80075518 + 0x30)) + 0x410)) = temp_fs0_2;
            func_8023DF7C(&D_80075568, &D_80075518, 0x12, 0xA, 0x28, 2);
            (*(s16 *)((s8 *)D_80075518 + 0x22)) = 0x40;
            goto block_45;
        }
    } else {
block_45:
        var_v0_2 = &D_8002D420;
    }
    temp = *var_v0_2 & 1;
    temp_v0_3 = D_80075598 + 4;
    if (temp) {
        temp_fv0_2 = *(f32 *)0x2186A0;
        temp_fv1_3 = (*(f32 *)((s8 *)temp_v0_3 + 8)) * temp_fv0_2;
        temp_s0_2 = temp_v0_3 - 0x34;
        temp_fv1f = (*(f32 *)((s8 *)temp_v0_3 + 0x14)) * temp_fv0_2;
        sp38[0] = 0;
        sp38[1] = 0;
        temp_fv0f_2 = (*(f32 *)((s8 *)temp_v0_3 + 0x20)) * temp_fv0_2;
        D_8006A5B4 = 3;
        sp38[2] = temp_fv0_2;
        sp48[0] = temp_fv1_3;
        sp48[1] = temp_fv1f;
        sp48[2] = temp_fv0f_2;
        sp48[0] = temp_fv1_3 + (*(f32 *)((s8 *)temp_s0_2 + 0x24));
        sp48[2] = temp_fv0f_2 + (*(f32 *)((s8 *)temp_s0_2 + 0x2C));
        sp48[1] = temp_fv1f + (*(f32 *)((s8 *)temp_s0_2 + 0x28));
        func_802401D0(temp_v0_3 - 0x10, sp48, 0x3F800000);
        if (D_8006A588 == 0) {
            if (func_802C7FF4() != 0) {
                if (func_802C7A50() != 0) {
                    var_a2_3 = 0x21;
                    goto block_57;
                }
            }
        } else if (func_802C7A50() != 0) {
            if ((*(s16 *)((s8 *)D_80075518 + 4)) == 0x3E) {
                var_a2_3 = 0x4B;
            } else if ((*(s16 *)((s8 *)D_80075518 + 4)) == 0x3F) {
                var_a2_3 = 0x4C;
            } else {
                var_a2_3 = 0x1B;
            }
block_57:
            func_8023DF7C(temp_s0_2, &D_80075518, var_a2_3, 0xA, 0x1E, 2);
        }
    }
    if (!(D_8002D420 & 4)) {
        if ((D_8002D420 & 8) && (var_s2 != 0) && (var_s1 != 0)) {
            var_a0 = &D_8007558C - 0x24;
            if (func_802CA6E0(&D_8007558C) != 0.0f) {
                var_a2_4 = 0x1D;
                goto block_71;
            }
        }
    } else if ((var_s2 != 0) && (var_s1 != 0)) {
        var_a0 = &D_8007558C - 0x24;
        if (func_802CA45C(&D_8007558C) != 0.0f) {
            var_a2_4 = 0x1C;
block_71:
            func_8023DF7C(var_a0, &D_80075518, var_a2_4, 0xA, 0x28, 2);
        }
    }
}
