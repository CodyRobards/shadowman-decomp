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

s32 func_80229B08();
s32 func_80229B5C();
s32 func_80229BB0();
s32 func_80229E74();
extern s8 D_8002C1BC;
extern u16 D_80052776;

void *func_80229BF8(void *arg0) {
    u16 temp_v0;
    
    u16 temp_v1;
    u16 temp_v1_2;
    u16 temp_v1_3;
    u16 var_v0_2;
    void *var_a1;
void *__repair_phase_var_a1;
    void *var_s1;
    void *var_v0_1;
    void *var_v0_2_;

    var_s1 = M2C_FIELD(arg0, void **, 0x28);
    if (M2C_FIELD(arg0, u16 *, 0x36) & 0x100) {
        temp_v0 = M2C_FIELD(arg0, u16 *, 0x38) + (D_80052776 * 0x10);
        M2C_FIELD(arg0, u16 *, 0x38) = temp_v0;
        if ((s16) temp_v0 >= 0xFF) {
            M2C_FIELD(arg0, u16 *, 0x38) = 0xFFU;
            M2C_FIELD(arg0, u16 *, 0x36) &= 0xFEFF;
            goto block_5;
        }
        var_v0_1 = var_s1;
        if (var_s1 == NULL) {
            return M2C_FIELD(arg0, void **, 0x30);
        }
        /* Duplicate return node #36. Try simplifying control flow for better match */
        return var_v0_1;
    }
block_5:
    temp_v1 = M2C_FIELD(arg0, u16 *, 0x36);
    if (temp_v1 & 0x10) {
        func_80229B08(arg0, var_s1);
        M2C_FIELD(arg0, u16 *, 0x36) = 0U;
        return NULL;
    }
    if (temp_v1 & 0x40) {
        do { func_80229B08(arg0, var_s1); } while (0);
        var_s1 = M2C_FIELD(arg0, void **, 0x30);
        M2C_FIELD(arg0, void **, 0x28) = var_s1;
        var_v0_2 = M2C_FIELD(arg0, u16 *, 0x36) & 0xFF3F;
        M2C_FIELD(arg0, u16 *, 0x36) = var_v0_2;
        if (func_80229BB0(M2C_FIELD(arg0, void **, 0x30)) == 0) {
            M2C_FIELD(var_s1, s32 *, 8) = func_80229E74(var_s1);
        }
    } else {
        if (temp_v1 & 0x20) {
            if (var_s1 != NULL) {
                func_80229B08(arg0, var_s1);
                if (!(M2C_FIELD(var_s1, u8 *, 0x14) & 2) && !(M2C_FIELD(arg0, u16 *, 0x36) & 0x200)) {
                    temp_v0 = M2C_FIELD(arg0, u16 *, 0x34);
                    M2C_FIELD(arg0, u16 *, 0x34) = (u16) (temp_v0 + 1);
                    *(s32 *)(arg0 + ((s32) (temp_v0 << 0x10) >> 0xE)) = M2C_FIELD(arg0, void **, 0x28);
                }
                M2C_FIELD(arg0, u16 *, 0x36) &= 0xFDFF;
            }
            var_s1 = M2C_FIELD(arg0, void **, 0x30);
            M2C_FIELD(arg0, void **, 0x28) = var_s1;
            var_v0_2 = M2C_FIELD(arg0, u16 *, 0x36) & 0xFF5F;
            M2C_FIELD(arg0, u16 *, 0x36) = var_v0_2;
            if (func_80229BB0(M2C_FIELD(arg0, void **, 0x30)) == 0) {
                M2C_FIELD(var_s1, s32 *, 8) = func_80229E74(var_s1);
            }
        }
    }
    temp_v1_2 = M2C_FIELD(arg0, u16 *, 0x36);
    if (temp_v1_2 & 8) {
        if (temp_v1_2 & 0x400) {
            M2C_FIELD(arg0, u16 *, 0x36) = (u16) ((temp_v1_2 | 0x880) & 0xFBFF);
            D_8002C1BC = 1;
        } else {
            M2C_FIELD(arg0, u16 *, 0x36) = (u16) (temp_v1_2 & 0xFF77);
            func_80229B08(arg0, var_s1);
            var_s1 = M2C_FIELD(arg0, void **, 0x30);
            M2C_FIELD(arg0, void **, 0x28) = var_s1;
            func_80229B5C(arg0, var_s1);
            if (func_80229BB0(var_s1) == 0) {
                M2C_FIELD(var_s1, s32 *, 8) = func_80229E74(var_s1);
            }
            M2C_FIELD(arg0, void **, 0x30) = NULL;
        }
    }
    if (M2C_FIELD(arg0, u16 *, 0x36) & 1) {
        M2C_FIELD(arg0, u16 *, 0x36) = (u16) ((M2C_FIELD(arg0, u16 *, 0x36) & 0xFFFE) | 0x190);
        M2C_FIELD(arg0, void **, 0x30) = NULL;
        goto block_34;
    }
    if (M2C_FIELD(arg0, u16 *, 0x36) & 4) {
        M2C_FIELD(arg0, u16 *, 0x36) = (u16) ((M2C_FIELD(arg0, u16 *, 0x36) & 0xFFFB) | 0x1C0);
        temp_v1_3 = M2C_FIELD(arg0, u16 *, 0x34) - 1;
        M2C_FIELD(arg0, u16 *, 0x34) = temp_v1_3;
        var_a1 = *(s32 *)(arg0 + ((s32) (temp_v1_3 << 0x10) >> 0xE));
        M2C_FIELD(arg0, void **, 0x30) = var_a1;
        func_80229B5C(arg0, var_a1);
        goto block_34;
    }
    if (M2C_FIELD(arg0, u16 *, 0x36) & 2) {
        __repair_phase_var_a1 = M2C_FIELD(arg0, void **, 0x30);
        M2C_FIELD(arg0, u16 *, 0x36) = (u16) ((M2C_FIELD(arg0, u16 *, 0x36) & 0xFFFD) | 0x1A0);
block_33:
        func_80229B5C(arg0, __repair_phase_var_a1);
block_34:
        M2C_FIELD(arg0, u16 *, 0x38) = 0U;
    }
    var_v0_2_ = var_s1;
    return var_v0_2_;
}
