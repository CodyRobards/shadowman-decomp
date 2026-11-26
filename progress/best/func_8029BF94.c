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

extern unsigned short D_8005EA0E;
extern int D_8005EA0C;
extern float D_8007DB8C;
extern unsigned char D_8007DB81;
s32 func_80109918();
s32 func_80109A1C();
s32 func_80113AD0();
f32 func_8022EBE8(f32);                             /* extern */
f32 func_8022EC3C(f32, f32 *);                      /* extern */
s32 func_80268E6C();
s32 func_8029706C();
s32 func_8029B14C();
s32 func_8029FB2C(f32 *, s32, f32, s32, s32, s32); /* extern */
extern u8 D_80036AF0;
extern char D_80036B10[];
extern s32 D_800752D0;
extern char D_8007DB78[];

void func_8029BF94(f32 *arg0) {
    f32 sp18;
    f32 sp1C;
    f32 sp20;
    f32 sp28;
    f32 sp2C;
    f32 sp30;
    s32 var_a2;
    s32 var_a3;
    f32 *var_a0;
    f32 temp_fs0;
    f32 temp_fs0_2;
    f32 temp_fs0_3;
    f32 temp_fs0_4;
    f32 temp_fv0;
    f32 temp_fv0_2;
    f32 temp_fv0f;
    f32 temp_fv0f_2;
    f32 temp_fv0f_3;
    s32 *var_v1;
    s32 temp_a0;
    s32 temp_a0_2;
    s32 var_v0;
    s8 temp_v1;
    u16 temp_s3;
    u32 var_s0;

    temp_s3 = D_8005EA0E;
    D_8005EA0C = -1;
    func_8029706C(M2C_FIELD(arg0, u8 *, 0x72), arg0);
    temp_v1 = M2C_FIELD(arg0, s8 *, 0x73);
    if (temp_v1 != 0) {
        var_v1 = (s32 *)0x80060000;
        if (temp_v1 != 1) {
            var_v0 = temp_s3 << 0x10;
        } else {
            temp_fv0f = M2C_FIELD(arg0, f32 *, 0x4C);
            if (temp_fv0f > 0.0f) {
                M2C_FIELD(arg0, f32 *, 0x4C) = (f32) (temp_fv0f - *(f32 *)0x215C10);
            }
            temp_fv0 = M2C_FIELD(arg0, f32 *, 0x54) - D_8007DB8C;
            M2C_FIELD(arg0, f32 *, 0x54) = temp_fv0;
            if (temp_fv0 <= 0.0f) {
                M2C_FIELD(arg0, f32 *, 0x54) = 0.0f;
            }
            temp_a0 = *((M2C_FIELD(arg0, u8 *, 0x72) * 4) + D_80036B10);
            if (temp_a0 != 0) {
                func_80109A1C(temp_a0);
                *((M2C_FIELD(arg0, u8 *, 0x72) * 4) + D_80036B10) = 0;
            }
            temp_fv0f_2 = *(f32 *)0x215C14;
            var_v1 = &D_8005EA0C;
            if (M2C_FIELD(arg0, f32 *, 0x54) <= temp_fv0f_2) {
                M2C_FIELD((M2C_FIELD(arg0, u8 *, 0x72) + D_8007DB78), s8 *, 0x48) = 0;
                M2C_FIELD(arg0, f32 *, 0x54) = temp_fv0f_2;
                M2C_FIELD(arg0, s8 *, 0x73) = 0;
                goto block_32;
            }
            goto block_33;
        }
    } else {
        temp_fv0_2 = M2C_FIELD(arg0, f32 *, 0x54) - D_8007DB8C;
        M2C_FIELD(arg0, f32 *, 0x54) = temp_fv0_2;
        if (temp_fv0_2 <= 0.0f) {
            M2C_FIELD(arg0, f32 *, 0x54) = 0.0f;
        }
        temp_fs0 = *(f32 *)0x215BE4;
        if (M2C_FIELD(arg0, f32 *, 0x54) <= temp_fs0) {
            if ((func_80268E6C(5, -0x64) == -0x64) || (D_8007DB81 == 1)) {
                D_80036AF0 = 1;
                if (*((M2C_FIELD(arg0, u8 *, 0x72) * 4) + D_80036B10) == 0) {
                    *((M2C_FIELD(arg0, u8 *, 0x72) * 4) + D_80036B10) = func_80109918(arg0, 0x7F, *(s16 *)0x216BDC);
                }
                M2C_FIELD(arg0, f32 *, 0x54) = *(f32 *)(f32 *)0x215BE8;
            } else {
                D_80036AF0 = 0;
                temp_a0_2 = *((M2C_FIELD(arg0, u8 *, 0x72) * 4) + D_80036B10);
                if (temp_a0_2 != 0) {
                    func_80109A1C(temp_a0_2);
                    *((M2C_FIELD(arg0, u8 *, 0x72) * 4) + D_80036B10) = 0;
                }
                M2C_FIELD((M2C_FIELD(arg0, u8 *, 0x72) + D_8007DB78), s8 *, 0x48) = 0;
                M2C_FIELD(arg0, f32 *, 0x54) = temp_fs0;
            }
        }
        if (D_80036AF0 != 0) {
            if (D_800752D0 == 0) {
                temp_fv0f_3 = M2C_FIELD(arg0, f32 *, 0x4C);
                var_s0 = 0;
                if (temp_fv0f_3 < *(f32 *)0x215BEC) {
                    M2C_FIELD(arg0, f32 *, 0x4C) = (f32) (temp_fv0f_3 + *(f32 *)0x215BF0);
                    temp_fs0_2 = func_8022EC3C(*(f32 *)0x215BF4, arg0) + (M2C_FIELD(arg0, f32 *, 0x4C) * *(f32 *)0x215BF8);
                    sp18 = func_8022EBE8(temp_fs0_2);
                    sp1C = func_8022EBE8(temp_fs0_2);
                    var_a0 = arg0;
                    var_a2 = 0x3F7D70A4;
                    var_a3 = 0x40A00000;
                    sp20 = func_8022EBE8(temp_fs0_2);
                    goto block_22;
                }
                temp_fs0_3 = *(f32 *)0x215BFC;
                do {
                    sp18 = func_8022EBE8(temp_fs0_3);
                    sp1C = func_8022EBE8(temp_fs0_3);
                    var_s0 += 1;
                    sp20 = func_8022EBE8(temp_fs0_3);
                    func_8029B14C(arg0, &sp18, 0x3F666666, 0x41700000, 2);
                } while (var_s0 < 3U);
                if ((func_80113AD0() % 10) >= 8) {
                    sp20 = 0.0f;
                    sp18 = 0.0f;
                    temp_fs0_4 = *(f32 *)0x215C08;
                    sp1C = func_8022EC3C(*(f32 *)0x215C00, arg0) + *(f32 *)0x215C04;
                    sp28 = M2C_FIELD(arg0, f32 *, 0) + func_8022EBE8(temp_fs0_4);
                    sp2C = M2C_FIELD(arg0, f32 *, 4);
                    var_a0 = &sp28;
                    var_a2 = 0x3F666666;
                    var_a3 = 0x41700000;
                    sp30 = M2C_FIELD(arg0, f32 *, 8) + func_8022EBE8(temp_fs0_4);
block_22:
                    func_8029B14C(var_a0, &sp18, var_a2, var_a3, 2);
                }
            }
            func_8029FB2C(arg0, 0x40000000, M2C_FIELD(arg0, f32 *, 0x4C) * *(f32 *)0x215C0C, 0xFF, 0x96, 0);
            var_v1 = (s32 *)0x80060000;
        } else {
block_32:
            var_v1 = &D_8005EA0C;
        }
block_33:
        var_v0 = temp_s3 << 0x10;
    }
    *var_v1 = var_v0 >> 0x10;
}
