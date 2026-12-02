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
/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */

s32 func_80239974();
s32 func_8025DAB8();
s32 func_8025DCDC();
s32 func_8025DD7C();
s32 func_80296738();
s32 func_802968C0();
s32 func_802972BC();
extern char D_8002C63C[];
extern char D_8007DB78[];

void func_8029CD30(void *arg0) {
    char *__base_D_8002C63C;
    char sp10[0x18];
    s32 sp28[8];
    s32 pad_stack[32];
    f32 sp68;
    f32 sp6C;
    f32 sp70;
    s32 sp74;
    s32 sp78;
    s32 sp7C;
    u8 sp80;
    s32 sp90;
    f32 spA0;
    f32 spB0;
    f32 spC0;
    s32 var_a1;
    s32 var_a2;
    char *var_v1;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f2;
    f32 temp_f3;
    f32 temp_f7;
    s32 temp_v0;
    s8 temp_v1;
    u32 var_a0;

    temp_f0 = (*(f32 *)((s8 *)arg0 + 0x54)) - D_8007DB8C;
    (*(f32 *)((s8 *)arg0 + 0x54)) = temp_f0;
    if (temp_f0 <= 0.0f) {
        (*(f32 *)((s8 *)arg0 + 0x54)) = 0.0f;
    }
    temp_v1 = (*(s8 *)((s8 *)arg0 + 0x73));
    if (temp_v1 == 0) {
        func_802972BC(arg0);
        (*(f32 *)((s8 *)arg0 + 0x1C)) -= (D_8007DB8C * *(f32 *)0x215C70);
    } else if ((temp_v1 == 1) && ((*(f32 *)((s8 *)arg0 + 0x54)) <= 0.0f)) {
        temp_f0_2 = *(f32 *)0x215C74;
        (*(f32 *)((s8 *)arg0 + 0x50)) = temp_f0_2;
        (*(f32 *)((s8 *)arg0 + 0x54)) = temp_f0_2;
        (*(s8 *)((s8 *)arg0 + 0x73)) = (s8) ((u8) (*(s8 *)((s8 *)arg0 + 0x73)) + 1);
    }
    __base_D_8002C63C = D_8002C63C;
    temp_v0 = func_80296738((*(s32 *)((s8 *)(((*(s32 *)((s8 *)arg0 + 0x6C)) * 0x10) + __base_D_8002C63C) + 8)));
    sp90 = temp_v0;
    if (temp_v0 != 0) {
        sp28[4] = (*(s32 *)((s8 *)arg0 + 4));
        sp28[3] = (*(s32 *)((s8 *)arg0 + 0));
        sp28[5] = (*(s32 *)((s8 *)arg0 + 8));
        sp28[1] = (*(s32 *)((s8 *)arg0 + 0x28));
        sp28[0] = (*(s32 *)((s8 *)arg0 + 0x24));
        sp28[2] = (*(s32 *)((s8 *)arg0 + 0x2C));
        sp74 = func_802968C0((*(s32 *)((s8 *)arg0 + 0x6C)), 0);
        sp78 = 0;
        sp7C = 0;
        if ((*(s8 *)((s8 *)arg0 + 0x73)) == 0) {
            sp80 = 0xFF;
        } else {
            temp_f0_3 = ((*(f32 *)((s8 *)arg0 + 0x54)) / (*(f32 *)((s8 *)arg0 + 0x50))) * *(f32 *)0x215C78;
            temp_f7 = *(f32 *)0x215C7C;
            if (temp_f7 <= temp_f0_3) {
                sp80 = (s32) (temp_f0_3 - temp_f7) | 0x80000000;
            } else {
                sp80 = (u8) (s32) temp_f0_3;
            }
        }
        sp28[6] = (*(f32 *)((s8 *)arg0 + 0x4C));
        func_8025DAB8(sp28, &sp28[7]);
        if ((*(s8 *)((s8 *)arg0 + 0x73)) != 2) {
            var_a1 = 2;
            var_a2 = 4;
          func_8025DD7C(sp10, var_a1, var_a2, -1);
        } else {
            var_a0 = 0;
            var_v1 = &spA0;
            do {
                *(f32 *)var_v1 = 0.0f;
                var_a0 += 1;
                var_v1 += 4;
            } while (var_a0 < 0xCU);
            temp_f3 = *(f32 *)0x215C80;
            temp_f2 = *(f32 *)0x215C84;
            spB0 = temp_f2;
            spA0 = (((*(f32 *)((s8 *)arg0 + 0x50)) - (*(f32 *)((s8 *)arg0 + 0x54))) * temp_f3) + temp_f2;
            spC0 = (((*(f32 *)((s8 *)arg0 + 0x50)) - (*(f32 *)((s8 *)arg0 + 0x54))) * temp_f3) + temp_f2;
            func_80239974(&sp28[7], &spA0, &sp28[7]);
            sp70 = 0.0f;
            sp6C = 0.0f;
            sp68 = 0.0f;
            func_8025DCDC(sp80, 0xFF, 0xFF, 0xFF);
            var_a1 = 6;
            var_a2 = 6;
          func_8025DD7C(sp10, var_a1, var_a2, -1);
        }
    }
}
