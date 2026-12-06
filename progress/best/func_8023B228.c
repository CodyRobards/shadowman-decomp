/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */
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

/* the jump table's data is not in the project: the switch below is cut where its jump was and its cases are not drafted (import the table's bytes, e.g. memory_regions.json for an overlay, and regenerate) */
M2C_UNK func_8023B83C(void *);        /* extern */
s32 func_80246834(void *, void *);                  /* extern */
extern M2C_UNK D_80052770;
extern M2C_UNK jtbl_2024B8;

void func_8023B228(void *arg0, s32 arg1) {
    s32 temp_a0_2;
    s32 temp_a0_3;
    s32 temp_a0_4;
    s32 temp_a0_5;
    s32 temp_v0;
    s32 temp_v0_2;
    s32 temp_v1;
    s32 temp_v1_2;
    s32 temp_v1_3;
    s32 temp_v1_4;
    s32 temp_v1_5;
s32 __repair_result_temp_v1_5;
    s32 temp_v1_6;
    s32 var_a1;
    s32 var_v0;
    u32 temp_a0;
    void *temp_s1;
    void *temp_s2;

    var_a1 = arg1;
    temp_s1 = M2C_FIELD(arg0, M2C_UNK **, 0x68);
    temp_s2 = M2C_FIELD(temp_s1, M2C_UNK **, 0x10);
    if (M2C_FIELD(temp_s2, s32 *, 0) & 1) {
        M2C_FIELD(arg0, f32 *, 0x18) = (f32) (M2C_FIELD(arg0, f32 *, 0x18) + (M2C_FIELD(temp_s2, f32 *, 0x14) * D_80074BC0));
        M2C_FIELD(arg0, f32 *, 0x1C) = (f32) (M2C_FIELD(arg0, f32 *, 0x1C) + (M2C_FIELD(temp_s2, f32 *, 0x18) * D_80074BC0));
        M2C_FIELD(arg0, f32 *, 0x20) = (f32) (M2C_FIELD(arg0, f32 *, 0x20) + (M2C_FIELD(temp_s2, f32 *, 0x1C) * D_80074BC0));
    }
    if (M2C_FIELD(temp_s2, s32 *, 0) & 2) {
        temp_v1 = M2C_FIELD(temp_s1, s32 *, 0xC);
        if (temp_v1 != 0) {
            if (temp_v1 == 1) {
                temp_v1_2 = M2C_FIELD(temp_s1, s32 *, 4) + M2C_FIELD(&D_80052770, s32 *, 4);
                M2C_FIELD(temp_s1, s32 *, 4) = temp_v1_2;
                temp_a0_2 = M2C_FIELD(temp_s2, s32 *, 4);
                if (temp_a0_2 < temp_v1_2) {
                    M2C_FIELD(temp_s1, s32 *, 4) = (s32) (temp_v1_2 - temp_a0_2);
                    temp_v1_3 = M2C_FIELD(temp_s1, s32 *, 0) + 1;
                    M2C_FIELD(temp_s1, s32 *, 0) = temp_v1_3;
                    temp_a0_3 = M2C_FIELD(temp_s2, s32 *, 8);
                    if (temp_v1_3 >= temp_a0_3) {
                        M2C_FIELD(temp_s1, s32 *, 0) = (s32) (temp_v1_3 - temp_a0_3);
                        M2C_FIELD(temp_s1, s16 *, 0x14) = 0;
                    }
                }
            } else if (temp_v1 == 2) {
                temp_v1_4 = M2C_FIELD(temp_s1, s32 *, 4) + M2C_FIELD(&D_80052770, s32 *, 4);
                M2C_FIELD(temp_s1, s32 *, 4) = temp_v1_4;
                temp_a0_4 = M2C_FIELD(temp_s2, s32 *, 4);
                if (temp_a0_4 < temp_v1_4) {
                    M2C_FIELD(temp_s1, s32 *, 4) = (s32) (temp_v1_4 - temp_a0_4);
                    var_v0 = M2C_FIELD(temp_s1, s32 *, 0) + 1;
                    M2C_FIELD(temp_s1, s32 *, 0) = var_v0;
                    goto block_19;
                }
            } else if (temp_v1 == 3) {
                temp_a0_5 = M2C_FIELD(temp_s1, s32 *, 4) + M2C_FIELD(&D_80052770, s32 *, 4);
                M2C_FIELD(temp_s1, s32 *, 4) = temp_a0_5;
                var_a1 = M2C_FIELD(temp_s2, s32 *, 4) * 3;
                if (var_a1 < temp_a0_5) {
                    M2C_FIELD(temp_s1, s32 *, 4) = (s32) (temp_a0_5 - var_a1);
                    if (M2C_FIELD(temp_s1, u8 *, 0x16) != 0) {
                        temp_v0 = M2C_FIELD(temp_s1, s32 *, 0) - 1;
                        M2C_FIELD(temp_s1, s32 *, 0) = temp_v0;
                        if (temp_v0 < 0) {
                            M2C_FIELD(temp_s1, s32 *, 0) = 0;
                        }
                    } else {
                        temp_v0_2 = M2C_FIELD(temp_s1, s32 *, 0) + 1;
                        M2C_FIELD(temp_s1, s32 *, 0) = temp_v0_2;
                        __repair_result_temp_v1_5 = M2C_FIELD(temp_s2, s32 *, 8);
                        if (temp_v0_2 >= __repair_result_temp_v1_5) {
                            M2C_FIELD(temp_s1, s32 *, 0) = (s32) (__repair_result_temp_v1_5 - 1);
                            M2C_FIELD(temp_s1, u8 *, 0x16) = 1U;
                        }
                    }
                }
            }
        } else {
            temp_v1_5 = M2C_FIELD(temp_s1, s32 *, 0);
block_19:
            temp_v1_6 = M2C_FIELD(temp_s2, s32 *, 8);
            if (temp_v1_5 >= temp_v1_6) {
                M2C_FIELD(temp_s1, s32 *, 0) = (s32) (temp_v1_6 - 1);
            }
        }
        M2C_FIELD(*(s32 *)((M2C_FIELD(temp_s1, s32 *, 0) * 0x10) + M2C_FIELD(temp_s2, s32 *, 0x10)), u16 *, 0x3C) = (u16) M2C_FIELD(M2C_FIELD(arg0, M2C_UNK **, 0x64), u16 *, 0x3C);
        M2C_FIELD(arg0, M2C_UNK **, 0x64) = (void *) *(s32 *)((M2C_FIELD(temp_s1, s32 *, 0) * 0x10) + M2C_FIELD(temp_s2, s32 *, 0x10));
        M2C_FIELD(arg0, s32 *, 0x80) = (s32) M2C_FIELD(((M2C_FIELD(temp_s1, s32 *, 0) * 0x10) + M2C_FIELD(temp_s2, s32 *, 0x10)), s32 *, 0xC);
        func_8023B83C(arg0);
    }
    if (M2C_FIELD(temp_s2, s32 *, 0) & 4) {
        temp_a0 = *M2C_FIELD(arg0, u32 **, 0x6C);
        if (temp_a0 < 5U) {
            goto *(void *)*(s32 *)((temp_a0 * 4) + &jtbl_2024B8);
        }
        /* Duplicate return node #35. Try simplifying control flow for better match */
        func_80246834(temp_s1, arg0); return;
    }
    return func_80246834(temp_s1, arg0);
}
