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

M2C_UNK func_8025DAB8(f32 *, M2C_UNK *);            /* extern */
M2C_UNK func_8025DCDC(s32, s32, s32, s32);          /* extern */
M2C_UNK func_8025DD7C(M2C_UNK *, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
s32 func_80296738(s32);                             /* extern */
s32 func_802968C0(M2C_UNK, M2C_UNK);                /* extern */
M2C_UNK func_802A5D00(void *, M2C_UNK *);           /* extern */
f32 func_802A65D0(void *, M2C_UNK, M2C_UNK);        /* extern */
extern s32 D_8002C874;
extern s32 D_8002C884;

void func_802B471C(void *arg0) {
    M2C_UNK sp10;
    f32 sp28;
    f32 sp2C;
    f32 sp30;
    f32 sp34;
    f32 sp38;
    f32 sp3C;
    f32 sp40;
    M2C_UNK sp44;
    s32 sp74;
    s32 sp78;
    s32 sp7C;
    u8 sp80;
    s32 sp90;
    f32 spA0;
    f32 spA4;
    f32 spA8;
    f32 spB0;
    f32 spB4;
    f32 spB8;
    f32 temp_f0;
    f32 temp_f7;
    f32 temp_f7_2;
    f32 temp_f7_3;
    s32 var_s1;
    s32 var_s2_2;
    u8 temp_v0;
    u8 var_s2;

    if (M2C_FIELD(arg0, s8 *, 0x51) == 0) {
        sp34 = M2C_FIELD(arg0, f32 *, 0x54);
        sp38 = M2C_FIELD(arg0, f32 *, 0x58);
        sp3C = M2C_FIELD(arg0, f32 *, 0x5C);
        sp28 = M2C_FIELD(arg0, f32 *, 0x84);
        sp2C = M2C_FIELD(arg0, f32 *, 0x88);
        sp30 = M2C_FIELD(arg0, f32 *, 0x8C);
        sp74 = func_802968C0(0x24, 0);
        sp7C = 0;
        sp78 = 0;
        sp80 = 0xFF;
        sp90 = func_80296738(D_8002C884);
        sp40 = func_802A65D0(arg0, 0x3F800000, 0x3F733333);
        func_802A5D00(arg0 + 0x6C, &sp44);
        if (sp90 != 0) {
            func_8025DD7C(&sp10, 2, 6, -1);
            spA0 = M2C_FIELD(arg0, f32 *, 0x54) - (2.0f * M2C_FIELD(arg0, f32 *, 0x6C));
            spA4 = M2C_FIELD(arg0, f32 *, 0x58) - (2.0f * M2C_FIELD(arg0, f32 *, 0x70));
            spA8 = M2C_FIELD(arg0, f32 *, 0x5C) - (2.0f * M2C_FIELD(arg0, f32 *, 0x74));
            spB0 = M2C_FIELD(arg0, f32 *, 0x84) - (2.0f * M2C_FIELD(arg0, f32 *, 0x90));
            var_s2 = sp80;
            spB4 = M2C_FIELD(arg0, f32 *, 0x88) - (2.0f * M2C_FIELD(arg0, f32 *, 0x94));
            var_s1 = 0;
            spB8 = M2C_FIELD(arg0, f32 *, 0x8C) - (2.0f * M2C_FIELD(arg0, f32 *, 0x98));
loop_3:
            spA0 -= 2.0f * M2C_FIELD(arg0, f32 *, 0x6C);
            spA4 -= 2.0f * M2C_FIELD(arg0, f32 *, 0x70);
            spA8 -= 2.0f * M2C_FIELD(arg0, f32 *, 0x74);
            spB0 -= 2.0f * M2C_FIELD(arg0, f32 *, 0x90);
            temp_v0 = var_s2 - (sp80 / 5);
            var_s2 = temp_v0;
            spB4 -= 2.0f * M2C_FIELD(arg0, f32 *, 0x94);
            var_s1 += 1;
            spB8 -= 2.0f * M2C_FIELD(arg0, f32 *, 0x98);
            sp34 = spA0;
            sp38 = spA4;
            sp3C = spA8;
            sp28 = spB0;
            sp2C = spB4;
            sp30 = spB8;
            sp80 = temp_v0;
            func_8025DD7C(&sp10, 2, 6, -1);
            if ((u32) (var_s1 & 0xFF) < 3U) {
                goto loop_3;
            }
        }
    } else {
        temp_f0 = (M2C_FIELD(arg0, f32 *, 0x30) / M2C_FIELD(arg0, f32 *, 0x2C)) * *(f32 *)0x216A84;
        temp_f7 = *(f32 *)0x216A88;
        if (temp_f7 <= temp_f0) {
            var_s2_2 = ((s32) (temp_f0 - temp_f7) | 0x80000000) & 0xFF;
        } else {
            var_s2_2 = (s32) temp_f0 & 0xFF;
        }
        if (var_s2_2 != 0) {
            sp34 = M2C_FIELD(arg0, f32 *, 0x54);
            sp38 = M2C_FIELD(arg0, f32 *, 0x58);
            sp3C = M2C_FIELD(arg0, f32 *, 0x5C);
            sp28 = M2C_FIELD(arg0, f32 *, 0x84);
            sp2C = M2C_FIELD(arg0, f32 *, 0x88);
            sp30 = M2C_FIELD(arg0, f32 *, 0x8C);
            sp74 = func_802968C0(0x23, 0);
            sp7C = 0;
            sp78 = 0;
            sp80 = 0xFF;
            sp90 = func_80296738(D_8002C874);
            temp_f7_2 = *(f32 *)0x216A8C;
            sp40 = temp_f7_2 - ((M2C_FIELD(arg0, f32 *, 0x30) / M2C_FIELD(arg0, f32 *, 0x2C)) * temp_f7_2);
            func_8025DAB8(&sp28, &sp44);
            func_8025DCDC(var_s2_2, var_s2_2, var_s2_2, var_s2_2);
            func_8025DD7C(&sp10, 6, 0x46, -1);
            temp_f7_3 = *(f32 *)0x216A90;
            sp28 += temp_f7_3;
            sp2C += temp_f7_3;
            sp30 += temp_f7_3;
            func_8025DAB8(&sp28, &sp44);
            func_8025DD7C(&sp10, 6, 0x46, -1);
        }
    }
}
