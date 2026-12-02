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

s32 func_80268E6C(M2C_UNK, s32);                    /* extern */
M2C_UNK func_802A6548(M2C_UNK *, M2C_UNK);          /* extern */
extern M2C_UNK D_8007558C;
extern u8 D_8007DB81;

s32 func_802A6650(void *arg0) {
    M2C_UNK var_a0;
    f32 temp_fs0;
    f32 var_fv0;
    s32 temp_v0;
    s32 temp_v0_2;
    u32 temp_v1;
    u32 temp_v1_2;
    void *temp_a0;

    if (D_8007DB81 != 1) {
        temp_a0 = M2C_FIELD(arg0, void **, 8);
        temp_v0 = M2C_FIELD(temp_a0, s32 *, 4);
        switch (temp_v0) {                          /* irregular */
        case 0:
            temp_v1 = M2C_FIELD(arg0, u32 *, 0);
            if (temp_v1 != 0xD) {
                if (temp_v1 < 0xEU) {
                    temp_v0_2 = 1;
                    if (temp_v1 != temp_v0_2) {
                        return 1;
                    }
                    if ((f32) func_80268E6C(6, (s32) -M2C_FIELD(temp_a0, f32 *, 0x2C)) != -M2C_FIELD(M2C_FIELD(arg0, void **, 8), f32 *, 0x2C)) {
                        func_802A6548(&D_8007558C, 0x16);
                        goto __shared_return_0;
                    }
                    /* Duplicate return node #24. Try simplifying control flow for better match */
                    return 1;
                }
                var_a0 = 9;
                if (temp_v1 < 0x10U) {
                    var_fv0 = M2C_FIELD(M2C_FIELD(arg0, void **, 8), f32 *, 0x2C);
                    goto block_16;
                }
                goto block_23;
            }
            var_fv0 = M2C_FIELD(temp_a0, f32 *, 0x2C);
            var_a0 = 7;
block_16:
            if ((f32) func_80268E6C(var_a0, (s32) -var_fv0) != -M2C_FIELD(M2C_FIELD(arg0, void **, 8), f32 *, 0x2C)) {
                goto __shared_return_0;
            }
            /* Duplicate return node #24. Try simplifying control flow for better match */
            return 1;
        case 1:
            temp_v1_2 = M2C_FIELD(arg0, u32 *, 0);
            if (temp_v1_2 != 9) {
                if (temp_v1_2 != 4) {
                    temp_fs0 = *(f32 *)0x2162C8;
                    temp_v0_2 = func_80268E6C(5, (s32) -(M2C_FIELD(temp_a0, f32 *, 0x2C) * temp_fs0));
                    if ((f32) temp_v0_2 != -(M2C_FIELD(M2C_FIELD(arg0, void **, 8), f32 *, 0x2C) * temp_fs0)) {
                        if (temp_v0_2 == 0) {
                            func_80268E6C(5, 0);
                            __shared_return_0:
    return 0;
                        }
                        /* Duplicate return node #24. Try simplifying control flow for better match */
                        return 1;
                    }
                    goto block_23;
                }
                /* Duplicate return node #24. Try simplifying control flow for better match */
                return 1;
            }
            goto block_23;
        default:
            return 1;
        }
    } else {
block_23:
        return 1;
    }
}
