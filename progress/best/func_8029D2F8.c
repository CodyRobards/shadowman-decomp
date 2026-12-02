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
extern float D_8007DB8C;
/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64 -ffast-math -fno-schedule-insns, tried by autopilot */

s32 func_8025DCDC();
s32 func_8025DD7C();
s32 func_80260AAC();
s32 func_80296738();
s32 func_802968C0();
extern s32 D_8002C6C4;
extern char D_80075568[];
extern char D_8007DB78[];
extern char D_8007DB88[];

void func_8029D2F8(void *arg0) {
    float *__base_D_8007DB8C;
    s32 *__base_D_80075568;
    char sp10[0x18];
    char frame_extent[0x78];
    s32 sp28;
    f32 sp2C;
    s32 sp30;
    f32 sp34;
    f32 sp38;
    f32 sp3C;
    f32 sp40;
    
    s8 sp80;
    s32 sp90;
    f32 spA0[3];
    s32 var_s0;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f0_4;
    f32 temp_f7;
    s32 temp_v0;
    s32 var_a0;
    f32 temp;

    if (M2C_FIELD(arg0, s8 *, 0x73) == 0) {
        f32 temp_f7_a1;
        float *__base_D_8007DB8C_a1;
        __base_D_8007DB8C_a1 = &D_8007DB8C;
        M2C_FIELD(arg0, f32 *, 0x28) += ((*__base_D_8007DB8C_a1) * *(f32 *)0x215CB4);
        __base_D_80075568 = D_80075568;
        do { } while (0);
        temp_f0 = M2C_FIELD(arg0, f32 *, 0) - M2C_FIELD(__base_D_80075568, f32 *, 0x24);
        spA0[0] = temp_f0;
        temp_f0_2 = M2C_FIELD(arg0, f32 *, 4) - M2C_FIELD(__base_D_80075568, f32 *, 0x28);
        spA0[1] = temp_f0_2;
        temp_f7_a1 = M2C_FIELD(arg0, f32 *, 8) - M2C_FIELD(__base_D_80075568, f32 *, 0x2C);
        spA0[2] = temp_f7_a1;
        temp = *(f32 *)0x215CB8;
        if (((temp_f0 * temp_f0) + (temp_f0_2 * temp_f0_2) + (temp_f7_a1 * temp_f7_a1)) < temp) {
            func_80260AAC();
            M2C_FIELD(arg0, s8 *, 0x73) = (s8) ((u8) M2C_FIELD(arg0, s8 *, 0x73) + 1);
        }
    } else {
        M2C_FIELD(arg0, f32 *, 0x28) += ((*__base_D_8007DB8C) * *(f32 *)0x215CBC);
        M2C_FIELD(arg0, f32 *, 0x4C) += ((*__base_D_8007DB8C) * *(f32 *)0x215CC0);
        temp_f0_3 = M2C_FIELD(arg0, f32 *, 0x54) - (*__base_D_8007DB8C);
        M2C_FIELD(arg0, f32 *, 0x54) = temp_f0_3;
        if (temp_f0_3 <= 0.0f) {
            M2C_FIELD(arg0, f32 *, 0x54) = 0.0f;
        }
    }
    temp_v0 = func_80296738(D_8002C6C4);
    sp90 = temp_v0;
    if (temp_v0 != 0) {
      s32 sp74[3];
        sp34 = M2C_FIELD(arg0, f32 *, 0);
        sp38 = M2C_FIELD(arg0, f32 *, 4);
        sp3C = M2C_FIELD(arg0, f32 *, 8);
        sp28 = M2C_FIELD(arg0, s32 *, 0x24);
        sp2C = M2C_FIELD(arg0, f32 *, 0x28);
        sp30 = M2C_FIELD(arg0, s32 *, 0x2C);
        sp74[0] = func_802968C0(8, 0);
        sp74[2] = 0;
        sp74[1] = 0;
        sp80 = 0xFF;
        sp40 = M2C_FIELD(arg0, f32 *, 0x4C);
        var_a0 = 0xFF;
        if (M2C_FIELD(arg0, s8 *, 0x73) != 0) {
            temp_f0_4 = (M2C_FIELD(arg0, f32 *, 0x54) / M2C_FIELD(arg0, f32 *, 0x50)) * *(f32 *)0x215CC4;
            temp_f7 = *(f32 *)0x215CC8;
            var_s0 = 6;
            if (!(temp_f7 <= temp_f0_4)) {
                func_8025DCDC((s32) temp_f0_4 & 0xFF, 0xFF, 0xFF, 0xFF);
            } else {
                var_a0 = (s32) (temp_f0_4 - temp_f7); var_a0 = var_a0 | 0x80000000;
                goto block_11;
            }
        } else {
            var_s0 = 4;
block_11:
            func_8025DCDC(var_a0 & 0xFF, 0xFF, 0xFF, 0xFF);
        }
        func_8025DD7C(sp10, 4, var_s0, 0);
    }
}
