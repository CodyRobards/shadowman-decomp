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

M2C_UNK func_802244AC(M2C_UNK *, M2C_UNK);          /* extern */
M2C_UNK func_802397D0(s32);                         /* extern */
M2C_UNK func_8023981C(s32);                         /* extern */
M2C_UNK func_802398C8(s32, M2C_UNK *, s32);         /* extern */
M2C_UNK func_80239974(M2C_UNK *, f32 *, M2C_UNK *); /* extern */
M2C_UNK func_8025DAB8(void *, M2C_UNK *);           /* extern */
s32 func_80296738(s32);                             /* extern */
void *func_802968C0(s32, s32);                      /* extern */
extern s32 D_8002C1B0;
extern M2C_UNK D_8002C63C;
extern s32 D_8005EA2C;
extern M2C_UNK D_8007DB78;

void func_8029C8AC(void *arg0) {
    M2C_UNK sp10;
    f32 sp28;
    f32 sp2C;
    f32 sp30;
    f32 sp34;
    f32 sp38;
    f32 sp3C;
    f32 sp40;
    M2C_UNK sp44;
    f32 sp68;
    f32 sp6C;
    f32 sp70;
    void *sp74;
    s32 sp78;
    s32 sp7C;
    u8 sp80;
    s32 sp90;
    f32 spA0;
    f32 spB0;
    f32 spC0;
    f32 *var_v1;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f7;
    f32 temp_f7_2;
    s32 temp_a0;
    s32 temp_v0_2;
    u16 temp_a1;
    u32 var_a0;
    u32 var_a0_2;
    void *temp_s0;
    void *temp_v0;
    void *var_v1_2;

    M2C_FIELD(arg0, f32 *, 0) = (f32) (M2C_FIELD(arg0, f32 *, 0) + (M2C_FIELD(arg0, f32 *, 0x18) * M2C_FIELD(&D_8007DB78, f32 *, 0x14)));
    M2C_FIELD(arg0, f32 *, 4) = (f32) (M2C_FIELD(arg0, f32 *, 4) + (M2C_FIELD(arg0, f32 *, 0x1C) * M2C_FIELD(&D_8007DB78, f32 *, 0x14)));
    M2C_FIELD(arg0, f32 *, 8) = (f32) (M2C_FIELD(arg0, f32 *, 8) + (M2C_FIELD(arg0, f32 *, 0x20) * M2C_FIELD(&D_8007DB78, f32 *, 0x14)));
    temp_f0 = M2C_FIELD(arg0, f32 *, 0x54) - M2C_FIELD(&D_8007DB78, f32 *, 0x14);
    temp_s0 = M2C_FIELD(arg0, M2C_UNK **, 0x44);
    M2C_FIELD(arg0, f32 *, 0x54) = temp_f0;
    if (temp_f0 <= 0.0f) {
        M2C_FIELD(arg0, f32 *, 0x54) = 0.0f;
    }
    if (M2C_FIELD(arg0, u8 *, 0x72) & 1) {
        temp_f7 = *(f32 *)0x215C50;
        M2C_FIELD(temp_s0, f32 *, 0xC) = (f32) (M2C_FIELD(temp_s0, f32 *, 0xC) * temp_f7);
        M2C_FIELD(temp_s0, f32 *, 0x10) = (f32) (M2C_FIELD(temp_s0, f32 *, 0x10) * temp_f7);
        M2C_FIELD(temp_s0, f32 *, 0x14) = (f32) (M2C_FIELD(temp_s0, f32 *, 0x14) * temp_f7);
    }
    M2C_FIELD(temp_s0, f32 *, 0) = (f32) (M2C_FIELD(temp_s0, f32 *, 0) + (M2C_FIELD(temp_s0, f32 *, 0xC) * M2C_FIELD(&D_8007DB78, f32 *, 0x14)));
    M2C_FIELD(temp_s0, f32 *, 4) = (f32) (M2C_FIELD(temp_s0, f32 *, 4) + (M2C_FIELD(temp_s0, f32 *, 0x10) * M2C_FIELD(&D_8007DB78, f32 *, 0x14)));
    M2C_FIELD(temp_s0, f32 *, 8) = (f32) (M2C_FIELD(temp_s0, f32 *, 8) + (M2C_FIELD(temp_s0, f32 *, 0x14) * M2C_FIELD(&D_8007DB78, f32 *, 0x14)));
    temp_v0 = func_802968C0(M2C_FIELD(arg0, s32 *, 0x6C), M2C_FIELD(arg0, s32 *, 0x58));
    if (temp_v0 != NULL) {
        temp_v0_2 = func_80296738(M2C_FIELD(((M2C_FIELD(arg0, s32 *, 0x6C) * 0x10) + &D_8002C63C), s32 *, 8));
        sp90 = temp_v0_2;
        if (temp_v0_2 != 0) {
            sp34 = M2C_FIELD(arg0, f32 *, 0);
            sp38 = M2C_FIELD(arg0, f32 *, 4);
            sp3C = M2C_FIELD(arg0, f32 *, 8);
            sp74 = temp_v0;
            sp30 = 0.0f;
            sp2C = 0.0f;
            sp28 = 0.0f;
            sp7C = 0;
            sp78 = 0;
            sp40 = M2C_FIELD(arg0, f32 *, 0x4C);
            temp_f0_2 = (M2C_FIELD(arg0, f32 *, 0x54) / M2C_FIELD(arg0, f32 *, 0x50)) * *(f32 *)0x215C54;
            temp_f7_2 = *(f32 *)0x215C58;
            if (temp_f7_2 <= temp_f0_2) {
                sp80 = (s32) (temp_f0_2 - temp_f7_2) | 0x80000000;
            } else {
                sp80 = (u8) (s32) temp_f0_2;
            }
            func_8025DAB8(arg0 + 0x24, &sp44);
            var_a0 = 0;
            var_v1 = &spA0;
            do {
                *var_v1 = 0.0f;
                var_a0 += 1;
                var_v1 += 4;
            } while (var_a0 < 0xCU);
            spA0 = M2C_FIELD(temp_s0, f32 *, 0);
            spB0 = M2C_FIELD(temp_s0, f32 *, 4);
            spC0 = M2C_FIELD(temp_s0, f32 *, 8);
            func_80239974(&sp44, &spA0, &sp44);
            sp68 = M2C_FIELD(arg0, f32 *, 0);
            sp6C = M2C_FIELD(arg0, f32 *, 4);
            sp70 = M2C_FIELD(arg0, f32 *, 8);
            func_802397D0(D_8005EA2C + 0x3C);
            temp_a0 = D_8005EA2C + 0x3C;
            func_802398C8(temp_a0, &sp44, temp_a0);
            temp_a1 = M2C_FIELD(temp_v0, u16 *, 0x3A);
            var_a0_2 = 0;
            if (temp_a1 != 0) {
                var_v1_2 = M2C_FIELD(temp_v0, s32 *, 0x28) + 4;
                __repair_rows: {
                    var_a0_2 += 1;
                    M2C_FIELD(var_v1_2, u8 *, 3) = sp80;
                    M2C_FIELD(var_v1_2, u8 *, 2) = sp80;
                    M2C_FIELD(var_v1_2, u8 *, 1) = sp80;
                    M2C_FIELD(var_v1_2, u8 *, 0) = sp80;
                    var_v1_2 += 8;
                }
if (var_a0_2 < temp_a1) goto __repair_rows;
            }
            D_8002C1B0 = sp90;
            func_802244AC(&sp10, 1);
            func_8023981C(D_8005EA2C + 0x3C);
        }
    }
}
