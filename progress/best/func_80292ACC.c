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

extern M2C_UNK D_80036920;
extern u32 D_8003692C;
extern s32 D_80036934;
extern s32 D_80036940;
extern s32 D_80036944;
extern s32 D_80036948;
extern s32 D_80036950;

s32 func_80292ACC(s32 arg0, s32 arg1) {
    f32 temp_fv0;
    f32 temp_fv0_2;
    f32 temp_fv0f;
    f32 temp_fv0f_2;
    f32 temp_fv1f;
    s32 *temp_v0_2;
    s32 temp_a0;
    s32 var_a0;
    s32 var_v1;
    s32 var_v1_2;
    u32 temp_hi;
    u32 var_a2;
    void *temp_v0;
    void *temp_v1;
    void *var_a1;

    var_a1 = (arg1 * 0x34) + D_80036944;
    var_v1 = M2C_FIELD(var_a1, s32 *, 0x24);
    var_a2 = 0;
    if (var_v1 != -1) {
loop_2:
        if (var_a2 < 4U) {
            var_a1 += 4;
            if (var_v1 != arg0) {
                var_v1 = M2C_FIELD(var_a1, s32 *, 0x24);
                var_a2 += 1;
                if (var_v1 == -1) {
                    goto block_5;
                }
                goto loop_2;
            }
            var_v1_2 = (*(s32 *)((arg1 * 0x34) + D_80036944) & (1 << var_a2)) == 0;
        } else {
            goto block_5;
        }
    } else {
block_5:
        var_v1_2 = 0;
    }
    if (var_v1_2 == 1) {
        temp_v1 = (arg0 * 0x34) + D_80036944;
        temp_v0 = (arg1 * 0x34) + D_80036944;
        temp_fv0f = M2C_FIELD(temp_v1, f32 *, 4) - M2C_FIELD(temp_v0, f32 *, 4);
        temp_fv1f = M2C_FIELD(temp_v1, f32 *, 8) - M2C_FIELD(temp_v0, f32 *, 8);
        temp_fv0 = M2C_FIELD(temp_v1, f32 *, 0xC) - M2C_FIELD(temp_v0, f32 *, 0xC);
        temp_fv0_2 = ((temp_fv0f * temp_fv0f) + (temp_fv1f * temp_fv1f) + (temp_fv0 * temp_fv0)) * *(f32 *)0x2157FC;
        temp_fv0f_2 = *(f32 *)0x215800;
        if (temp_fv0f_2 <= temp_fv0_2) {
            var_a0 = (s32) (temp_fv0_2 - temp_fv0f_2) | 0x80000000;
        } else {
            var_a0 = (s32) temp_fv0_2;
        }
        if (var_a0 == 0) {
            var_a0 = 1;
        } else if ((u32) var_a0 >= (u32) D_8003692C) {
            var_a0 = D_8003692C - 1;
        }
        if (var_a0 == 0) {
            var_a0 = 1;
        } else if ((u32) var_a0 >= (u32) D_8003692C) {
            var_a0 = D_8003692C - 1;
        }
        temp_hi = (u32) (D_80036948 + var_a0) % (u32) M2C_FIELD(&D_80036920, u32 *, 0xC);
        temp_v0_2 = (temp_hi * 4) + D_80036940;
        temp_a0 = *temp_v0_2;
        *temp_v0_2 = temp_a0 + 1;
        D_80036950 += 1;
        *(s32 *)((((temp_hi * M2C_FIELD(&D_80036920, s32 *, 0x10)) + temp_a0) * 4) + D_80036934) = arg1;
        return 1;
    }
    return 0;
}
