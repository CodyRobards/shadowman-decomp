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

s32 func_80103878(s32, s32, s32); /* matched callee */
f32 func_8022EBE8(f32); /* matched callee */
void * func_80296BC0(void *, void *, s32); /* matched callee */
void * func_80299248(s32); /* matched callee */
extern M2C_UNK D_80036CC0;

/* Warning: Gap in callee-saved word stack region.
 * Saved: [0x20, 0x24, 0x28, 0x2c, 0x30, 0x38, 0x3c, 0x48, 0x4c], gap at: 0x40. */
void *func_8029E4BC(void *arg0, f32 arg1) {
    f32 sp10[3];
    f32 temp_fs0;
    f32 temp_fs1;
    f32 temp_fv0;
    f32 temp_fv1f;
    f32 var_fv0;
    f32 var_fv0_2;
    f32 var_fv0_3;
    s32 temp_v0_2;
    s32 temp_v1;
    s32 var_a0;
    s32 var_s1;
    s32 var_v0;
    u32 var_s0;
    void *temp_v0;

    temp_v0 = func_80296BC0(arg0, NULL, (s32) &D_80036CC0);
    if (temp_v0 != NULL) {
        temp_fv0 = *(f32 *)0x215D60;
        temp_fv1f = *(f32 *)0x215D68;
        M2C_FIELD(temp_v0, s8 *, 0x73) = 0;
        M2C_FIELD(temp_v0, f32 *, 0xC) = arg1;
        M2C_FIELD(temp_v0, f32 *, 0x50) = temp_fv0;
        M2C_FIELD(temp_v0, f32 *, 0x54) = temp_fv0;
        M2C_FIELD(temp_v0, f32 *, 0x4C) = *(f32 *)(f32 *)0x215D64;
        M2C_FIELD(temp_v0, f32 *, 0x2C) = 0.0f;
        M2C_FIELD(temp_v0, f32 *, 0x28) = 0.0f;
        M2C_FIELD(temp_v0, f32 *, 0x24) = 0.0f;
        if (!(temp_fv1f <= arg1)) {
            var_s1 = (s32) arg1;
            var_v0 = (u32) var_s1 < 0x15U;
        } else {
            var_s1 = (s32) (arg1 - temp_fv1f) | 0x80000000;
            var_v0 = (u32) var_s1 < 0x15U;
        }
        var_a0 = var_s1 * 4;
        if (var_v0 == 0) {
            var_s1 = 0x14;
            M2C_FIELD(temp_v0, f32 *, 0x4C) = *(f32 *)(f32 *)0x215D6C;
            var_a0 = 0x14 * 4;
        }
        temp_v0_2 = func_80103878(var_a0 + 8, 2, 0);
        M2C_FIELD(temp_v0, s32 *, 0x44) = temp_v0_2;
        if (temp_v0_2 != 0) {
            var_s0 = 0;
            M2C_FIELD(temp_v0_2, s32 *, 4) = (s32) (temp_v0_2 + 8);
            M2C_FIELD(temp_v0_2, s32 *, 0) = var_s1;
            if (var_s1 != 0) {
                temp_fs1 = *(f32 *)0x215D70;
                temp_fs0 = *(f32 *)0x215D74;
                do {
                    sp10[0] = func_8022EBE8(temp_fs1);
                    sp10[1] = func_8022EBE8(temp_fs1);
                    sp10[2] = func_8022EBE8(temp_fs1);
                    if (sp10[0] < 0.0f) {
                        var_fv0 = sp10[0] - temp_fs0;
                    } else {
                        var_fv0 = sp10[0] + temp_fs0;
                    }
                    sp10[0] = var_fv0;
                    if (!(sp10[1] < 0.0f)) {
                        var_fv0_2 = sp10[1] + temp_fs0;
                    } else {
                        var_fv0_2 = sp10[1] - temp_fs0;
                    }
                    sp10[1] = var_fv0_2;
                    if (!(sp10[2] < 0.0f)) {
                        var_fv0_3 = sp10[2] + temp_fs0;
                    } else {
                        var_fv0_3 = sp10[2] - temp_fs0;
                    }
                    sp10[2] = var_fv0_3;
                    temp_v1 = var_s0 * 4;
                    var_s0 += 1;
                    *(s32 *)(temp_v1 + M2C_FIELD(temp_v0_2, s32 *, 4)) = func_80299248((s32) sp10);
                } while (var_s0 < (u32) var_s1);
                return temp_v0;
            }
            goto block_23;
        }
        M2C_FIELD(temp_v0, s32 *, 0x44) = 0;
block_23:
        /* Duplicate return node #24. Try simplifying control flow for better match */
        return temp_v0;
    }
    return temp_v0;
}
