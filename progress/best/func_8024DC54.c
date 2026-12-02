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
extern M2C_UNK jtbl_203048;

struct __rows___base_jtbl_203048_4 { struct { s32 m0; } e[1]; };
M2C_UNK *func_8024DC54(void *arg0) {
    M2C_UNK *__base_jtbl_203048;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f7;
    f32 temp_f7_2;
    f32 temp_f7_3;
    f32 var_f0;
    f32 var_f0_2;
    f32 var_f0_3;
    u32 temp_v1;
    void *temp_s1;

    temp_s1 = M2C_FIELD(arg0, M2C_UNK **, 8);
    temp_v1 = *M2C_FIELD(temp_s1, u32 **, 0x6C);
    if (temp_v1 < 5U) {
        __base_jtbl_203048 = &jtbl_203048;
        return (((struct __rows___base_jtbl_203048_4 *)__base_jtbl_203048)->e[temp_v1].m0);
    }
    temp_f7 = M2C_FIELD(temp_s1, f32 *, 0x18);
    temp_f2 = *(f32 *)0x203074;
    if (temp_f2 < temp_f7) {
        var_f0 = temp_f7 - temp_f2;
        goto block_31;
    }
    if (temp_f7 < 0.0f) {
        var_f0 = temp_f7 + temp_f2;
block_31:
        M2C_FIELD(temp_s1, f32 *, 0x18) = var_f0;
    }
    temp_f7_2 = M2C_FIELD(temp_s1, f32 *, 0x1C);
    temp_f2_2 = *(f32 *)0x203078;
    if (temp_f2_2 < temp_f7_2) {
        var_f0_2 = temp_f7_2 - temp_f2_2;
        goto block_36;
    }
    if (temp_f7_2 < 0.0f) {
        var_f0_2 = temp_f7_2 + temp_f2_2;
block_36:
        M2C_FIELD(temp_s1, f32 *, 0x1C) = var_f0_2;
    }
    temp_f7_3 = M2C_FIELD(temp_s1, f32 *, 0x20);
    temp_f2_3 = *(f32 *)0x20307C;
    if (temp_f2_3 < temp_f7_3) {
        var_f0_3 = temp_f7_3 - temp_f2_3;
        goto block_41;
    }
    if (temp_f7_3 < 0.0f) {
        var_f0_3 = temp_f7_3 + temp_f2_3;
block_41:
        M2C_FIELD(temp_s1, f32 *, 0x20) = var_f0_3;
    }
    return __base_jtbl_203048;
}
