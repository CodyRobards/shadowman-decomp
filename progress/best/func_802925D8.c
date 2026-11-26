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

M2C_UNK func_80103B98(s32 *);                       /* extern */
s32 *func_801043F8(s32, M2C_UNK, M2C_UNK);          /* extern */
s32 func_80104C50(s16);                             /* extern */
M2C_UNK func_80104DE0(s32);                         /* extern */
s32 func_80104EC4(s32 *, M2C_UNK, u32, s32);        /* extern */
s32 func_8011C020(s32 *, M2C_UNK *, M2C_UNK);       /* extern */
M2C_UNK func_80292830(s32, u32);                    /* extern */
extern M2C_UNK D_2157EC;
extern s32 D_80036920;
extern s32 *D_80036944;

s32 func_802925D8(s16 arg1) {
    s32 *temp_v0_3;
    s32 *var_t0;
    s32 *var_t1;
    s32 temp_a0_2;
    s32 temp_a2;
    s32 temp_v0;
    s32 temp_v0_2;
    s32 temp_v0_4;
    s32 temp_v0_5;
    s32 temp_v1;
    s32 temp_v1_2;
    s32 var_a3;
    s32 var_s0;
    s32 var_s2;
    s32 var_t2;
    s32 var_t3;
    s32 var_v0;
    u32 var_s1;
    u32 var_t4;
    void *temp_a0;

    temp_v0 = func_80104C50(arg1);
    var_v0 = 0;
    if (temp_v0 != 0) {
        temp_v0_2 = func_80104EC4(&D_80036920, 0x14, 1U, temp_v0);
        if ((temp_v0_2 != 1) || (func_8011C020(&D_80036920, &D_2157EC, 4) != 0) || (M2C_FIELD(&D_80036920, s32 *, 4) != temp_v0_2)) {
            func_80104DE0(temp_v0);
            return 0;
        }
        M2C_FIELD(&D_80036920, u32 *, 0x10) = (u32) M2C_FIELD(&D_80036920, u32 *, 8);
        temp_v0_3 = func_801043F8(M2C_FIELD(&D_80036920, u32 *, 8) * 0x34, 2, 0);
        D_80036944 = temp_v0_3;
        if (func_80104EC4(temp_v0_3, 0x34, M2C_FIELD(&D_80036920, u32 *, 8), temp_v0) != M2C_FIELD(&D_80036920, u32 *, 8)) {
            func_80104DE0(temp_v0);
            func_80103B98(D_80036944);
            D_80036944 = NULL;
            return 0;
        }
        func_80104DE0(temp_v0);
        var_t4 = 0;
        if (M2C_FIELD(&D_80036920, u32 *, 8) != 0) {
            var_t1 = D_80036944;
            do {
loop_9:
                var_t3 = 0;
                var_a3 = 0;
                var_t2 = 4;
                var_t0 = var_t1;
loop_10:
                temp_v1 = M2C_FIELD(var_t0, s32 *, 0x24);
                if (temp_v1 == -1) {
                    temp_a0 = var_t1 + var_t2;
                    temp_v0_4 = M2C_FIELD(temp_a0, s32 *, 0x24);
                    if (temp_v0_4 != temp_v1) {
                        var_t3 = 1;
                        temp_a2 = 1 << var_a3;
                        M2C_FIELD(var_t0, s32 *, 0x24) = temp_v0_4;
                        M2C_FIELD(temp_a0, s32 *, 0x24) = temp_v1;
                        temp_v0_5 = *var_t1;
                        temp_v1_2 = 1 << (var_a3 + 1);
                        *var_t1 = (temp_v0_5 & ~(temp_v1_2 | temp_a2)) | ((temp_v0_5 & temp_a2) * 2) | ((u32) (temp_v0_5 & temp_v1_2) >> 1);
                    }
                }
                var_t2 += 4;
                var_a3 += 1;
                var_t0 += 1;
                if (var_a3 < 3) {
                    goto loop_10;
                }
                if (var_t3 == 1) {
                    goto loop_9;
                }
                var_t4 += 1;
                var_t1 += 0x34;
            } while (var_t4 < (u32) M2C_FIELD(&D_80036920, u32 *, 8));
        }
        var_s1 = 0;
        if (M2C_FIELD(&D_80036920, u32 *, 8) != 0) {
            var_s2 = 0;
            do {
                var_s0 = 0;
loop_19:
                temp_a0_2 = M2C_FIELD((var_s2 + D_80036944 + (var_s0 * 4)), s32 *, 0x24);
                if (temp_a0_2 != -1) {
                    func_80292830(temp_a0_2, var_s1);
                }
                var_s0 += 1;
                if (var_s0 < 4) {
                    goto loop_19;
                }
                var_s1 += 1;
                var_s2 += 0x34;
            } while (var_s1 < (u32) M2C_FIELD(&D_80036920, u32 *, 8));
        }
        var_v0 = 1;
        /* Duplicate return node #24. Try simplifying control flow for better match */
        return var_v0;
    }
    return var_v0;
}
