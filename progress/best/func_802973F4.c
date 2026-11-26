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

extern float D_8007DB8C;
extern int D_8006A588;
extern float D_8006A590;
extern float D_8006A594;
extern float D_8006A598;
extern float D_80036B1C;
extern float D_80036B20;
extern float D_80036B24;
extern int D_8006A59C;
extern int D_8006A5A0;
extern float D_8005EA4C;
extern float D_8005EA44;
extern float D_8005EA48;
extern float D_8005EA40;
s32 func_80235F38();
s32 func_802401D0();
s32 func_80296F90(f32, void *, s32);        /* extern */
s32 func_802D0B28(s32, s32, s32, f32);          /* extern */
extern s32 D_8002D2B4;
extern char D_80036C90[];
extern s32 D_8005EA14;
extern s32 D_80061A10;
extern char D_8006A510[];
extern s32 D_8006A5B4;
extern char D_8007DB78[];
extern char D_8007DB88[];

s32 func_802973F4(void *arg0, f32 arg1) {
    f32 sp10;
    f32 sp14;
    f32 sp18;
    f32 sp20;
    f32 sp24;
    f32 sp28;
    f32 sp30;
    f32 sp34;
    f32 sp38;
    f32 sp40;
    f32 sp44;
    f32 sp48;
    f32 temp_a3;
    f32 temp_fa0;
    f32 temp_ft0;
    f32 temp_ft1;
    f32 temp_ft2;
    f32 temp_ft2f;
    f32 temp_ft3;
    f32 temp_fv0;
    f32 temp_fv0f;
    f32 temp_fv0f_2;
    f32 temp_fv1;
    f32 temp_t0;
    f32 temp_t1;
    s32 var_s3;
    s32 var_v0;
    s32 var_v0_2;

    var_s3 = 1;
    if (M2C_FIELD(arg0, f32 *, 0x18) == 0.0f) {
        var_v0_2 = 1 & 0xFF;
        if (M2C_FIELD(arg0, f32 *, 0x1C) == 0.0f) {
            if (M2C_FIELD(arg0, f32 *, 0x20) == 0.0f) {
                var_s3 = 0;
            }
            goto block_4;
        }
    } else {
block_4:
        var_v0_2 = var_s3 & 0xFF;
    }
    if (var_v0_2 != 0) {
        temp_a3 = M2C_FIELD(arg0, f32 *, 0);
        temp_t0 = M2C_FIELD(arg0, f32 *, 4);
        temp_t1 = M2C_FIELD(arg0, f32 *, 8);
        sp20 = temp_a3;
        sp24 = temp_t0;
        sp28 = temp_t1;
        sp10 = temp_a3;
        sp14 = temp_t0;
        sp18 = temp_t1;
        sp20 += M2C_FIELD(arg0, f32 *, 0x18) * D_8007DB8C;
        sp24 += M2C_FIELD(arg0, f32 *, 0x1C) * D_8007DB8C;
        sp28 += M2C_FIELD(arg0, f32 *, 0x20) * D_8007DB8C;
        var_v0 = func_802D0B28(D_8005EA14, D_8002D2B4, 0, temp_a3);
        if (var_v0 != 0) {
            D_8006A5B4 = 1;
            func_802401D0(&sp10, &sp20, 0x40800000);
            if (D_8006A588 == 1) {
                M2C_FIELD(arg0, f32 *, 0) = (f32) D_8006A590;
                M2C_FIELD(arg0, f32 *, 4) = (f32) D_8006A594;
                M2C_FIELD(arg0, f32 *, 8) = (f32) D_8006A598;
                if (sp24 <= D_8006A594) {
                    M2C_FIELD(arg0, f32 *, 0x18) = (f32) D_80036B1C;
                    M2C_FIELD(arg0, f32 *, 0x1C) = (f32) D_80036B20;
                    M2C_FIELD(arg0, f32 *, 0x20) = (f32) D_80036B24;
                    goto block_10;
                }
                D_80061A10 = D_8006A59C;
                func_80235F38(D_8006A5A0);
                sp30 = M2C_FIELD(arg0, f32 *, 0x18);
                sp34 = M2C_FIELD(arg0, f32 *, 0x1C);
                sp38 = M2C_FIELD(arg0, f32 *, 0x20);
                temp_ft2f = -D_8005EA4C;
                temp_fa0 = sp38 * temp_ft2f;
                temp_fv0 = (sp30 * D_8005EA4C) + (sp38 * D_8005EA44);
                temp_fv0f = -D_8005EA48;
                temp_ft3 = (sp30 * D_8005EA44) + temp_fa0;
                temp_ft2 = (sp34 * D_8005EA40) + (temp_fv0 * temp_fv0f);
                temp_ft1 = -temp_ft2;
                temp_fv1 = (sp34 * D_8005EA48) + (temp_fv0 * D_8005EA40);
                temp_fv0f_2 = (temp_ft1 * temp_fv0f) + (temp_fv1 * D_8005EA40);
                temp_ft0 = (temp_ft3 * D_8005EA44) + (temp_fv0f_2 * D_8005EA4C);
                sp40 = temp_ft3;
                sp44 = temp_ft2;
                sp48 = temp_fv1;
                sp44 = temp_ft1;
                sp34 = (temp_ft1 * D_8005EA40) + (temp_fv1 * D_8005EA48);
                sp30 = temp_ft0;
                sp38 = (temp_ft3 * temp_ft2f) + (temp_fv0f_2 * D_8005EA44);
                M2C_FIELD(arg0, f32 *, 0x18) = (f32) (temp_ft0 * arg1);
                M2C_FIELD(arg0, f32 *, 0x1C) = (f32) (sp34 * arg1);
                M2C_FIELD(arg0, f32 *, 0x20) = (f32) (sp38 * arg1);
                if (M2C_FIELD(arg0, s32 *, 0x48) == D_80036C90) {
                    func_80296F90(temp_fa0, arg0, 0);
                    return 0;
                }
block_10:
                return 0;
            }
            goto block_13;
        }
        /* Duplicate return node #16. Try simplifying control flow for better match */
        return var_v0;
    }
block_13:
    if (M2C_FIELD(arg0, f32 *, 0x54) != 0.0f) {
        M2C_FIELD(arg0, f32 *, 0) += (M2C_FIELD(arg0, f32 *, 0x18) * D_8007DB8C);
    }
    M2C_FIELD(arg0, f32 *, 4) += (M2C_FIELD(arg0, f32 *, 0x1C) * D_8007DB8C);
    var_v0 = var_s3;
    M2C_FIELD(arg0, f32 *, 8) += (M2C_FIELD(arg0, f32 *, 0x20) * D_8007DB8C);
    return var_v0;
}
