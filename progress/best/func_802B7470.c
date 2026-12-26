/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64 -mno-check-zero-division, tried by autopilot */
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
s32 func_802B7354(void); /* matched callee */
void func_802B7394(void *, s32); /* matched callee */
s32 func_802BA118(s32, u32); /* matched callee */
s32 func_802BA180(s32); /* matched callee */
extern s32 D_8007AFAC;
extern s32 D_8007BD80;
extern void *D_8007BD88;
extern s32 D_8007BD8C;

s32 func_802B7470(u8 arg0, void *arg1, s32 arg2) {
    f32 temp_fv0;
    s32 temp_v0;
    s32 temp_v0_2;
    s32 temp_v0_3;
    s32 temp_v0_4;
    s32 temp_v0_5;
    s32 var_a2;
    s32 var_s4;
    s32 var_v0;
    s32 var_v0_2;
    u8 var_v1_2;
    void *var_a1;
    void *var_s0;
    void *var_v1;

    var_s4 = 0;
    var_a2 = 0;
    var_s0 = NULL;
    var_v1 = D_8007BD88;
    var_a1 = NULL;
    if (var_v1 != NULL) {
        __repair_rows: {
            if (M2C_FIELD(var_v1, s32 *, 0) == arg1) {
                var_s4 = 1;
                var_a1 = var_v1;
            }
            var_v1 = M2C_FIELD(var_v1, M2C_UNK **, 0x28);
        }
if (var_v1 != NULL) goto __repair_rows;
    }
    var_v0 = 1;
    if (var_s4 == 1) {
        var_s0 = var_a1;
        if (var_a1 != NULL) {
            var_v1_2 = var_s4 & 0xFF;
            goto block_31;
        }
        /* Duplicate return node #47. Try simplifying control flow for better match */
        return var_v0;
    }
    if (arg0 != 1) {
        if ((arg0 != 0) && (arg0 < 9U)) {
            var_a2 = 0;
            if (arg0 >= 6U) {
                var_v0 = 0;
                if (*(s32 *)0x8007BD80 != 0) {
                    var_s0 = func_802B7354();
                    M2C_FIELD(var_s0, s8 *, 0x17) = 1;
                    M2C_FIELD(var_s0, M2C_UNK **, 0) = arg1;
                    M2C_FIELD(var_s0, s32 *, 8) = arg2;
                    M2C_FIELD(var_s0, s32 *, 0x20) = 0;
                    M2C_FIELD(var_s0, s8 *, 0x16) = 0;
                    M2C_FIELD(var_s0, s8 *, 0x18) = 0;
                    M2C_FIELD(var_s0, s8 *, 0x14) = 0;
                    M2C_FIELD(var_s0, s8 *, 0x15) = 0;
                    M2C_FIELD(var_s0, s8 *, 0x19) = 0;
                    M2C_FIELD(var_s0, f32 *, 0x1C) = *(f32 *)(f32 *)0x217CA4;
                    if (arg0 == 6) {
                        var_v0_2 = 1;
                    } else {
                        var_v0_2 = 3;
                        if (arg0 == 7) {
                            var_v0_2 = 2;
                        }
                    }
                    M2C_FIELD(var_s0, s32 *, 0x10) = var_v0_2;
                    temp_v0 = func_80103878(8, 2, 0);
                    M2C_FIELD(var_s0, s32 *, 0x24) = temp_v0;
                    if (temp_v0 != 0) {
                        temp_fv0 = *(f32 *)0x217CA8;
                        M2C_FIELD(temp_v0, f32 *, 0) = temp_fv0;
                        M2C_FIELD(temp_v0, f32 *, 4) = temp_fv0;
                        M2C_FIELD(var_s0, s8 *, 0x16) = 1;
                    }
                    M2C_FIELD(var_s0, s32 *, 4) = (s32) D_8007AFAC;
                    M2C_FIELD(var_s0, M2C_UNK **, 0x28) = (void *) D_8007BD88;
                    if (D_8007BD88 != NULL) {
                        M2C_FIELD(D_8007BD88, M2C_UNK **, 0x2C) = var_s0;
                    }
                    goto block_28;
                }
                /* Duplicate return node #47. Try simplifying control flow for better match */
                return var_v0;
            }
            goto block_30;
        }
        var_a2 = 0;
        goto block_30;
    }
    var_v0 = 0;
    if (D_8007BD80 != 0) {
        var_s0 = func_802B7354();
        M2C_FIELD(var_s0, s8 *, 0x16) = 0;
        M2C_FIELD(var_s0, s8 *, 0x18) = 0;
        M2C_FIELD(var_s0, s8 *, 0x17) = 0;
        M2C_FIELD(var_s0, u8 *, 0x14) = arg0;
        M2C_FIELD(var_s0, s8 *, 0x19) = 0;
        M2C_FIELD(var_s0, M2C_UNK **, 0) = arg1;
        M2C_FIELD(var_s0, s32 *, 8) = arg2;
        M2C_FIELD(var_s0, s32 *, 0x20) = 0;
        M2C_FIELD(var_s0, f32 *, 0x1C) = *(f32 *)(f32 *)0x217CA0;
        M2C_FIELD(var_s0, s32 *, 4) = (s32) D_8007AFAC;
        temp_v0_2 = func_802BA180((s32) M2C_FIELD(arg1, s8 *, 0x55));
        if (temp_v0_2 != -1) {
            temp_v0_3 = func_802BA118((s32) M2C_FIELD(arg1, u8 *, 0x40), (u32) temp_v0_2);
            if (temp_v0_3 != -1) {
                M2C_FIELD(var_s0, s32 *, 0xC) = temp_v0_3;
            }
        }
        M2C_FIELD(var_s0, M2C_UNK **, 0x28) = (void *) D_8007BD88;
        if (D_8007BD88 != NULL) {
            M2C_FIELD(D_8007BD88, M2C_UNK **, 0x2C) = var_s0;
        }
block_28:
        var_a2 = 1;
        M2C_FIELD(var_s0, s32 *, 0x2C) = 0;
        D_8007BD88 = var_s0;
        D_8007BD8C += 1;
block_30:
        var_v1_2 = var_s4 & 0xFF;
block_31:
        var_v0 = var_a2;
        if (var_v1_2 == 1) {
            if (arg0 != 2) {
                if (arg0 < 3U) {
                    if (arg0 != var_v1_2) {
                        return var_a2;
                    }
                    M2C_FIELD(var_s0, f32 *, 0x1C) = *(f32 *)(f32 *)0x217CAC;
                    temp_v0_4 = func_802BA180((s32) M2C_FIELD(arg1, s8 *, 0x55));
                    if (temp_v0_4 != -1) {
                        temp_v0_5 = func_802BA118((s32) M2C_FIELD(arg1, u8 *, 0x40), (u32) temp_v0_4);
                        if (temp_v0_5 != -1) {
                            M2C_FIELD(var_s0, s32 *, 0xC) = temp_v0_5;
                        }
                    }
                    M2C_FIELD(var_s0, s8 *, 0x14) = 1;
                    goto block_45;
                }
                if (arg0 != 4) {
                    return var_a2;
                }
                func_802B7394(var_s0, 1);
block_45:
                goto block_46;
            }
            var_v0 = var_a2;
            if (M2C_FIELD(var_s0, u8 *, 0x15) == 0) {
                M2C_FIELD(var_s0, u8 *, 0x15) = var_v1_2;
block_46:
                var_v0 = 1;
            }
            /* Duplicate return node #47. Try simplifying control flow for better match */
            return var_v0;
        }
        /* Duplicate return node #47. Try simplifying control flow for better match */
        return var_v0;
    }
    return var_v0;
}
