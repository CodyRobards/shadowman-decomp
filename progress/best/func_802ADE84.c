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

f32 func_8022EC3C(f32);                             /* extern */
M2C_UNK func_8025D960(f32 *);                       /* extern */
M2C_UNK func_8029B14C(void *, f32 *, M2C_UNK, M2C_UNK, s32); /* extern */
M2C_UNK func_8029FB2C(void *, M2C_UNK, f32, s32, s32, s32); /* extern */
M2C_UNK func_802A6808(void *);                      /* extern */
M2C_UNK func_802AE7D0(void *);                      /* extern */
extern M2C_UNK D_8007DB78;

void func_802ADE84(void *arg0) {
    f32 sp18;
    f32 sp1C;
    f32 sp20;
    f32 sp28;
    f32 sp2C;
    f32 sp30;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f2;
    f32 temp_f5;
    f32 temp_f5_2;
    f32 temp_f5_3;
    f32 var_a2;
    s32 var_a0_2;
    s32 var_a3;
    s32 var_a3_2;
    s32 var_v0;
    s32 var_v1;
    s8 temp_v1;
    u32 temp_v0_3;
    void *temp_a0;
    void *temp_s1;
    void *temp_v0;
    void *temp_v0_2;
    void *temp_v1_2;
    void *var_a0;

    temp_s1 = M2C_FIELD(arg0, M2C_UNK **, 0xC);
    temp_f5 = M2C_FIELD(arg0, f32 *, 0x30) - M2C_FIELD(&D_8007DB78, f32 *, 0x14);
    temp_a0 = M2C_FIELD(temp_s1, M2C_UNK **, 0x98);
    M2C_FIELD(arg0, f32 *, 0x30) = temp_f5;
    if (temp_f5 <= 0.0f) {
        M2C_FIELD(arg0, f32 *, 0x30) = 0.0f;
    }
    temp_v1 = M2C_FIELD(arg0, s8 *, 0x51);
    M2C_FIELD(arg0, f32 *, 0x34) = (f32) (M2C_FIELD(arg0, f32 *, 0x34) + (M2C_FIELD(&D_8007DB78, f32 *, 0x14) * *(f32 *)0x2166C4));
    if (temp_v1 == 0) {
        func_802A6808(arg0);
        M2C_FIELD(arg0, f32 *, 0x70) = (f32) (M2C_FIELD(arg0, f32 *, 0x70) - (M2C_FIELD(&D_8007DB78, f32 *, 0x14) * *(f32 *)0x2166C8));
        if (M2C_FIELD(arg0, f32 *, 0x30) <= *(f32 *)0x2166CC) {
            temp_f0 = *(f32 *)0x2166D0;
            M2C_FIELD(arg0, f32 *, 0x2C) = temp_f0;
            M2C_FIELD(arg0, f32 *, 0x30) = temp_f0;
            M2C_FIELD(arg0, s8 *, 0x51) = (s8) ((u8) M2C_FIELD(arg0, s8 *, 0x51) + 1);
        }
    } else if (temp_v1 == 1) {
        if (temp_s1 != NULL) {
            if (temp_a0 != NULL) {
                temp_v0 = M2C_FIELD(temp_a0, M2C_UNK **, 8);
                if (temp_v0 != NULL) {
                    sp28 = M2C_FIELD(temp_v0, f32 *, 0x24) - M2C_FIELD(arg0, f32 *, 0x54);
                    sp2C = M2C_FIELD(temp_v0, f32 *, 0x28) - M2C_FIELD(arg0, f32 *, 0x58);
                    sp30 = M2C_FIELD(temp_v0, f32 *, 0x2C) - M2C_FIELD(arg0, f32 *, 0x5C);
                    func_8025D960(&sp28);
                    temp_f2 = *(f32 *)0x2166D4;
                    sp28 *= temp_f2 - ((M2C_FIELD(arg0, f32 *, 0x30) / M2C_FIELD(arg0, f32 *, 0x2C)) * temp_f2);
                    sp2C *= temp_f2 - ((M2C_FIELD(arg0, f32 *, 0x30) / M2C_FIELD(arg0, f32 *, 0x2C)) * temp_f2);
                    sp30 *= temp_f2 - ((M2C_FIELD(arg0, f32 *, 0x30) / M2C_FIELD(arg0, f32 *, 0x2C)) * temp_f2);
                    M2C_FIELD(arg0, f32 *, 0x6C) = sp28;
                    M2C_FIELD(arg0, f32 *, 0x70) = sp2C;
                    M2C_FIELD(arg0, f32 *, 0x74) = sp30;
                }
            } else {
                M2C_FIELD(arg0, f32 *, 0x70) = (f32) (M2C_FIELD(arg0, f32 *, 0x70) - (M2C_FIELD(&D_8007DB78, f32 *, 0x14) * *(f32 *)0x2166D8));
            }
        }
        func_802A6808(arg0);
    }
    if (M2C_FIELD(arg0, s8 *, 0x51) != 2) {
        var_a0 = arg0 + 0x54;
        var_a3 = 0xFF;
        var_a2 = 500.0f;
        var_v0 = 0xF7;
    } else {
        temp_f0_2 = (M2C_FIELD(arg0, f32 *, 0x30) / M2C_FIELD(arg0, f32 *, 0x2C)) * *(f32 *)0x2166DC;
        temp_f5_2 = *(f32 *)0x2166E0;
        if (temp_f5_2 <= temp_f0_2) {
            var_a3_2 = (s32) (temp_f0_2 - temp_f5_2) | 0x80000000;
        } else {
            var_a3_2 = (s32) temp_f0_2;
        }
        temp_f0_3 = (M2C_FIELD(arg0, f32 *, 0x30) / M2C_FIELD(arg0, f32 *, 0x2C)) * *(f32 *)0x2166E4;
        temp_f5_3 = *(f32 *)0x2166E8;
        if (temp_f5_3 <= temp_f0_3) {
            var_v1 = (s32) (temp_f0_3 - temp_f5_3) | 0x80000000;
        } else {
            var_v1 = (s32) temp_f0_3;
        }
        var_a0 = arg0 + 0x54;
        var_a3 = var_a3_2 & 0xFF;
        var_a2 = (M2C_FIELD(arg0, f32 *, 0x30) / M2C_FIELD(arg0, f32 *, 0x2C)) * *(f32 *)0x2166EC;
        var_v0 = var_v1 & 0xFF;
    }
    func_8029FB2C(var_a0, 0x40000000, var_a2, var_a3, var_v0, 0);
    if (*(f32 *)0x2166F4 < func_8022EC3C(*(f32 *)0x2166F0)) {
        sp18 = -M2C_FIELD(arg0, f32 *, 0x6C);
        sp1C = -M2C_FIELD(arg0, f32 *, 0x70);
        sp20 = -M2C_FIELD(arg0, f32 *, 0x74);
        func_8029B14C(arg0 + 0x54, &sp18, 0x3F4CCCCD, 0x41F00000, 2);
    }
    if (temp_s1 != NULL) {
        var_a0_2 = 0xB;
        __repair_rows: {
            temp_v1_2 = temp_s1 + (var_a0_2 * 0xC);
            var_a0_2 -= 1;
            temp_v0_2 = temp_s1 + (var_a0_2 * 0xC);
            M2C_FIELD(temp_v1_2, s32 *, 8) = (s32) M2C_FIELD(temp_v0_2, s32 *, 8);
            M2C_FIELD(temp_v1_2, s32 *, 0xC) = (s32) M2C_FIELD(temp_v0_2, s32 *, 0xC);
            M2C_FIELD(temp_v1_2, s32 *, 0x10) = (s32) M2C_FIELD(temp_v0_2, s32 *, 0x10);
        }
if (var_a0_2 != 0) goto __repair_rows;
        M2C_FIELD(temp_s1, f32 *, 8) = (f32) (M2C_FIELD(arg0, f32 *, 0x54) - M2C_FIELD(arg0, f32 *, 0x6C));
        M2C_FIELD(temp_s1, f32 *, 0xC) = (f32) (M2C_FIELD(arg0, f32 *, 0x58) - M2C_FIELD(arg0, f32 *, 0x70));
        temp_v0_3 = M2C_FIELD(temp_s1, u32 *, 0) + 1;
        M2C_FIELD(temp_s1, u32 *, 0) = temp_v0_3;
        M2C_FIELD(temp_s1, f32 *, 0x10) = (f32) (M2C_FIELD(arg0, f32 *, 0x5C) - M2C_FIELD(arg0, f32 *, 0x74));
        if (temp_v0_3 >= 0xDU) {
            M2C_FIELD(temp_s1, u32 *, 0) = 0xCU;
        }
    }
    if (M2C_FIELD(arg0, f32 *, 0x30) <= 0.0f) {
        func_802AE7D0(arg0);
    }
}
