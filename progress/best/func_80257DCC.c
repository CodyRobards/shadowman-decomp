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

M2C_UNK func_80109318();   /* extern */
M2C_UNK func_8026E26C(M2C_UNK, s32);                /* extern */
s32 func_8026E2F4(M2C_UNK, s32);                    /* extern */
extern M2C_UNK D_2037C8;
extern M2C_UNK D_80052770;

void func_80257DCC(void *arg0) {
    f32 sp10;
    s32 sp14;
    s32 sp18;
    s32 sp1C;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f7;
    f32 temp_f7_2;
    s32 temp_v1;
    s32 var_v0;
    void *temp_s0;
    void *temp_s0_2;
    void *temp_s1;

    sp10 = M2C_FIELD(&D_2037C8, f32 *, 0);
    sp14 = M2C_FIELD(&D_2037C8, s32 *, 4);
    sp18 = M2C_FIELD(&D_2037C8, s32 *, 8);
    sp1C = M2C_FIELD(&D_2037C8, s32 *, 0xC);
    temp_s0 = M2C_FIELD(arg0, M2C_UNK **, 8);
    temp_s1 = M2C_FIELD(temp_s0, M2C_UNK **, 0x6C);
    temp_v1 = M2C_FIELD(temp_s1, s32 *, 0);
    if (temp_v1 != 1) {
        if (temp_v1 >= 2) {
            if (temp_v1 != 2) {
                if (temp_v1 != 3) {
                    return;
                }
                var_v0 = M2C_FIELD(&D_80052770, s32 *, 4);
                if (var_v0 != 0) {
                    __repair_rows: {
                        temp_f7 = (*(f32 *)0x2037E0 - M2C_FIELD(temp_s1, f32 *, 0xC)) * *(f32 *)0x2037E4;
                        temp_f0 = M2C_FIELD(temp_s1, f32 *, 8);
                        if (!(temp_f0 < temp_f7)) {
                            M2C_FIELD(temp_s1, f32 *, 8) = temp_f7;
                        } else {
                            M2C_FIELD(temp_s1, f32 *, 8) = (f32) (temp_f0 + *(f32 *)0x2037E8);
                        }
                        var_v0 -= 1;
                        M2C_FIELD(temp_s1, f32 *, 0xC) = (f32) (M2C_FIELD(temp_s1, f32 *, 0xC) + M2C_FIELD(temp_s1, f32 *, 8));
                    }
if (var_v0 != 0) goto __repair_rows;
                }
                temp_f7_2 = *(f32 *)0x2037EC;
                if (temp_f7_2 < M2C_FIELD(temp_s1, f32 *, 0xC)) {
                    M2C_FIELD(temp_s1, f32 *, 0xC) = temp_f7_2;
                    M2C_FIELD(temp_s1, s32 *, 0) = 4;
                    func_80109318(0x1C7, temp_s0 + 0x24, 0, M2C_FIELD(&D_2037C8, s32 *, 0xC));
                }
                M2C_FIELD(temp_s0, f32 *, 0x28) = (f32) (M2C_FIELD(temp_s1, f32 *, 0x10) + M2C_FIELD(temp_s1, f32 *, 0xC));
            } else {
                temp_f0_2 = M2C_FIELD(temp_s1, f32 *, 8) - *(f32 *)0x2037DC;
                M2C_FIELD(temp_s1, f32 *, 8) = temp_f0_2;
                if (temp_f0_2 < 0.0f) {
                    temp_s0_2 = temp_s0 + 0x24;
                    M2C_FIELD(temp_s1, s32 *, 0) = 3;
                    M2C_FIELD(temp_s1, f32 *, 8) = 0.0f;
                    func_80109318(0x1C6, temp_s0_2, 0, M2C_FIELD(&D_2037C8, s32 *, 0xC));
                    func_80109318((s16) (M2C_FIELD(temp_s1, u16 *, 6) + 0x1C5), temp_s0_2, 0);
                }
            }
        } else {
            if (temp_v1 != 0) {
                return;
            }
            M2C_FIELD(temp_s1, s32 *, 4) = (s32) M2C_FIELD(temp_s0, s16 *, 0x7A);
            M2C_FIELD(temp_s0, s16 *, 0x7A) = 0;
            if (func_8026E2F4(0x5E, M2C_FIELD(&D_2037C8, s32 *, 0xC)) != 0) {
                M2C_FIELD(temp_s0, f32 *, 0x28) = (f32) (M2C_FIELD(temp_s0, f32 *, 0x28) + *(f32 *)0x2037D8);
                M2C_FIELD(temp_s1, s32 *, 0) = 4;
                return;
            }
            M2C_FIELD(temp_s1, f32 *, 8) = (f32) (&sp10)[M2C_FIELD(temp_s1, s32 *, 4)];
            M2C_FIELD(temp_s1, s32 *, 0) = 1;
            M2C_FIELD(temp_s1, f32 *, 0x10) = (f32) M2C_FIELD(temp_s0, f32 *, 0x28);
        }
    } else if (M2C_FIELD(temp_s0, s16 *, 0x7A) == temp_v1) {
        func_8026E26C(0x5E, M2C_FIELD(&D_2037C8, s32 *, 0xC));
        M2C_FIELD(temp_s1, f32 *, 0xC) = 0.0f;
        M2C_FIELD(temp_s1, s32 *, 0) = 2;
    }
}
