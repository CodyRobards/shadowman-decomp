/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64 -ffast-math, tried by autopilot */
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

M2C_UNK func_8023DF7C(f32 *, M2C_UNK *, M2C_UNK, M2C_UNK, s32, s32); /* extern */
M2C_UNK func_802403D4(f32 *, f32 *, M2C_UNK);       /* extern */
M2C_UNK func_802C8DBC();                            /* extern */
extern M2C_UNK D_8002DBD0;
extern s32 D_80044E90;
extern M2C_UNK D_80044EB0;
extern M2C_UNK D_8006A510;
extern M2C_UNK D_80075518;
extern f32 D_80075568;
extern f32 D_8007558C;
extern M2C_UNK D_8007BD90;
extern M2C_UNK D_8007BE08;
extern s32 D_8007BE30;
extern void *D_8007BE7C;

/* Warning: Gap in callee-saved word stack region.
 * Saved: [0x48, 0x4c, 0x50, 0x54, 0x58, 0x5c, 0x60, 0x64, 0x68, 0x6c, 0x78, 0x7c], gap at: 0x70. */
void func_802BBD98(void) {
    f32 sp18[3];
    f32 sp28;
    f32 sp2C;
    f32 sp30;
    s32 sp38;
    s32 sp3C;
    s32 sp40;
    M2C_UNK var_a2;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f20;
    f32 temp_f20_2;
    f32 temp_f21;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f4;
    f32 var_f0;
    f32 var_f7;
    s32 var_a0;
    void *temp_v0;
    void *var_v1;

    if ((M2C_FIELD(&D_80044EB0, s32 *, 0x370) != 0) && (M2C_FIELD(&D_80044EB0, s16 *, 0x386) != 0) && (D_80044E90 == 0)) {
        var_a0 = 0;
        temp_f20 = *(f32 *)0x217FF4;
        var_v1 = &D_80044EB0 + 0x370;
loop_4:
        if (M2C_FIELD(var_v1, s32 *, 0x24) != 0) {
            temp_v0 = M2C_FIELD(var_v1, M2C_UNK **, 0x20);
            if (temp_v0 == NULL) {
                var_a0 += 1;
                goto block_37;
            }
            if (!(M2C_FIELD(M2C_FIELD(M2C_FIELD(temp_v0, M2C_UNK **, 0x88), M2C_UNK **, 0xC), u16 *, 0x18) & 2)) {
                var_a0 += 1;
block_37:
                var_v1 += 0xC;
                if (var_a0 >= 5) {

                } else {
                    goto loop_4;
                }
            } else {
                sp38 = M2C_FIELD(&D_80075568, s32 *, 0xC);
                sp3C = M2C_FIELD(&D_80075568, s32 *, 0x10);
                sp40 = M2C_FIELD(&D_80075568, s32 *, 0x14);
                M2C_FIELD(&D_80075568, s32 *, 0xC) = 0;
                M2C_FIELD(&D_80075568, s32 *, 0x10) = 0;
                M2C_FIELD(&D_80075568, s32 *, 0x14) = 0;
                if (M2C_FIELD(&D_8002DBD0, s32 *, 8) == 0) {
                    if (M2C_FIELD(&D_8002DBD0, s32 *, 0x18) == 0) {
                        var_a2 = 0x53;
                    } else {
                        var_a2 = 0x55;
                    }
                    func_8023DF7C(&D_80075568, &D_80075518, var_a2, 0xA, 0x19, 2);
                } else {
                    if (M2C_FIELD(&D_8002DBD0, s32 *, 0x18) == 0) {
                        var_a2 = 0x54;
                        func_8023DF7C(&D_80075568, &D_80075518, var_a2, 0xA, 0x19, 2);
                    }
                }
                temp_f0 = M2C_FIELD(&D_80075568, f32 *, 0x24) - M2C_FIELD(temp_v0, f32 *, 0x24);
                temp_f4 = M2C_FIELD(&D_80075568, f32 *, 0x28) - M2C_FIELD(temp_v0, f32 *, 0x28);
                temp_f2 = M2C_FIELD(&D_80075568, f32 *, 0x2C) - M2C_FIELD(temp_v0, f32 *, 0x2C);
                var_f7 = M2C_FIELD(&D_80075568, f32 *, 0x1C) - M2C_FIELD(temp_v0, f32 *, 0x1C);
                temp_f21 = (f32) sqrt((f64) ((temp_f0 * temp_f0) + (temp_f4 * temp_f4) + (temp_f2 * temp_f2)));
                if (var_f7 < 0.0f) {
                    do {
                        var_f7 += temp_f20;
                    } while (var_f7 < 0.0f);
                }
loop_20:
                if (temp_f20 <= var_f7) {
                    var_f7 -= temp_f20;
                    goto loop_20;
                }
                if ((*(f32 *)0x217FF8 < var_f7) && (var_f7 < *(f32 *)0x217FFC)) {
                    var_f0 = M2C_FIELD(temp_v0, f32 *, 0x1C) + *(f32 *)0x218000;
                    D_8007BE30 = -1;
                } else {
                    var_f0 = M2C_FIELD(temp_v0, f32 *, 0x1C);
                    D_8007BE30 = 1;
                }
                M2C_FIELD(&D_80075568, f32 *, 0x1C) = var_f0;
                M2C_FIELD(&D_8007BD90, f32 *, 4) = temp_f21;
                D_8007BE7C = temp_v0;
                sp18[0] = M2C_FIELD(&D_80075568, f32 *, 0x24);
                sp18[1] = M2C_FIELD(&D_80075568, f32 *, 0x28);
                sp18[2] = M2C_FIELD(&D_80075568, f32 *, 0x2C);
                func_802C8DBC();
                temp_f2_2 = M2C_FIELD(&D_80075568, f32 *, 0x24) - sp18[0];
                temp_f3 = M2C_FIELD(&D_80075568, f32 *, 0x2C) - sp18[2];
                M2C_FIELD(&D_8007BE08, f32 *, 0) = temp_f2_2;
                temp_f20_2 = (temp_f2_2 * temp_f2_2) + (temp_f3 * temp_f3);
                M2C_FIELD(&D_8007BE08, f32 *, 8) = temp_f3;
                M2C_FIELD(&D_8007BE08, f32 *, 4) = (f32) (M2C_FIELD(&D_80075568, f32 *, 0x28) - sp18[1]);
                if (*(f32 *)0x218004 < temp_f20_2) {
                    M2C_FIELD(&D_8007BD90, f32 *, 4) = (f32) -temp_f21;
                    D_8007BE7C = temp_v0;
                    func_802C8DBC();
                    temp_f3_2 = M2C_FIELD(&D_80075568, f32 *, 0x24) - sp18[0];
                    temp_f2_3 = M2C_FIELD(&D_80075568, f32 *, 0x2C) - sp18[2];
                    M2C_FIELD(&D_8007BE08, f32 *, 0) = temp_f3_2;
                    M2C_FIELD(&D_8007BE08, f32 *, 8) = temp_f2_3;
                    M2C_FIELD(&D_8007BE08, f32 *, 4) = (f32) (M2C_FIELD(&D_80075568, f32 *, 0x28) - sp18[1]);
                    if (temp_f20_2 < ((temp_f3_2 * temp_f3_2) + (temp_f2_3 * temp_f2_3))) {
                        M2C_FIELD(&D_8007BD90, f32 *, 4) = temp_f21;
                        D_8007BE7C = temp_v0;
                        func_802C8DBC();
                        M2C_FIELD(&D_8007BE08, f32 *, 0) = (f32) (M2C_FIELD(&D_80075568, f32 *, 0x24) - sp18[0]);
                        M2C_FIELD(&D_8007BE08, f32 *, 4) = (f32) (M2C_FIELD(&D_80075568, f32 *, 0x28) - sp18[1]);
                        M2C_FIELD(&D_8007BE08, f32 *, 8) = (f32) (M2C_FIELD(&D_80075568, f32 *, 0x2C) - sp18[2]);
                    }
                    if (*(f32 *)0x218008 < ((M2C_FIELD(&D_8007BE08, f32 *, 0) * M2C_FIELD(&D_8007BE08, f32 *, 0)) + (M2C_FIELD(&D_8007BE08, f32 *, 8) * M2C_FIELD(&D_8007BE08, f32 *, 8)))) {
                        D_8007BE7C = NULL;
                        func_8023DF7C(&D_80075568, &D_80075518, 0x12, 0xA, 0x19, 2);
                        M2C_FIELD(&D_80075518, s16 *, 0x22) = 0x4A;
                        M2C_FIELD(&D_80075568, f32 *, 0x24) = sp18[0];
                        M2C_FIELD(&D_80075568, f32 *, 0x28) = sp18[1];
                        M2C_FIELD(&D_80075568, f32 *, 0x2C) = sp18[2];
                        M2C_FIELD(&D_80075568, s32 *, 0xC) = sp38;
                        M2C_FIELD(&D_80075568, s32 *, 0x10) = sp3C;
                        M2C_FIELD(&D_80075568, s32 *, 0x14) = sp40;
                        return;
                    }
                    goto block_32;
                }
block_32:
                func_802403D4(sp18, &D_8007558C, 0x3F800000);
                if (M2C_FIELD(&D_8006A510, s32 *, 0x78) != 0) {
                    D_8007BE7C = NULL;
                    func_8023DF7C(&D_8007558C - 0x24, &D_80075518, 0x12, 0xA, 0x19, 2);
                    M2C_FIELD(&D_80075518, s16 *, 0x22) = 0x4A;
                    M2C_FIELD(&D_8007558C, f32 *, 0) = sp18[0];
                    M2C_FIELD(&D_8007558C, f32 *, 4) = sp18[1];
                    M2C_FIELD(&D_8007558C, f32 *, 8) = sp18[2];
                    return;
                }
                sp28 = M2C_FIELD(&D_8007558C, f32 *, 0);
                sp2C = M2C_FIELD(&D_8007558C, f32 *, 4);
                sp30 = M2C_FIELD(&D_8007558C, f32 *, 8);
                temp_f0_2 = *(f32 *)0x218010;
                sp28 += temp_f0_2;
                sp30 += temp_f0_2;
                sp2C = sp2C + *(f32 *)0x21800C + *(f32 *)0x218014;
                func_802403D4(&D_8007558C, &sp28, 0x40A00000);
                if ((M2C_FIELD(&D_8006A510, s32 *, 0x78) == 0) || (M2C_FIELD(&D_8006A510, s32 *, 0x98) != M2C_FIELD(D_8007BE7C, s32 *, 0x88))) {
                    D_8007BE7C = NULL;
                    func_8023DF7C(&D_80075568, &D_80075518, 0x12, 0xA, 0x19, 2);
                    M2C_FIELD(&D_80075518, s16 *, 0x22) = 0x4A;
                    M2C_FIELD(&D_8007558C, f32 *, 0) = sp18[0];
                    M2C_FIELD(&D_8007558C, f32 *, 4) = sp18[1];
                    M2C_FIELD(&D_8007558C, f32 *, 8) = sp18[2];
                }
            }
        }
    }
}
