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

M2C_UNK func_8022F7D0(void *, s32, void *, u32);    /* extern */
extern void *D_80059870;

void *func_8022F630(void *arg0) {
    s32 temp_a1;
    s32 var_s0;
    u16 var_a3;
    s32 var_a3_3;
    u32 var_a1_3;
    u32 var_a1_4;
    u32 var_a3_2;
    void *temp_a0;
    void *temp_a2;
    void *var_a1;
    void *var_a1_2;
    void *var_v1;
    void *var_v1_2;
    void *temp;

    var_a1 = D_80059870;
    var_a3 = 0;
loop_1:
    if (M2C_FIELD(arg0, s32 *, 0) != M2C_FIELD(var_a1, s32 *, 0)) {
        var_a3 += 1;
        goto block_11;
    }
    if (M2C_FIELD(arg0, s16 *, 4) != M2C_FIELD(var_a1, s16 *, 4)) {
        var_a3 += 1;
        goto block_11;
    }
    if (M2C_FIELD(var_a1, void **, 8) == NULL) {
    M2C_FIELD(var_a1, void **, 8) = arg0;
    M2C_FIELD(var_a1, u16 *, 0x18) = var_a3;
    return var_a1;
}
    else {
        var_a3 += 1;
block_11:
        var_a1 += 0x20;
        if (var_a3 >= 0x76CU) {
            var_a3_2 = 0;
            var_s0 = 0;
loop_13:
            temp = (void *)(var_s0); temp = (void *)((char *)temp + (s32)(D_80059870));
            temp_a2 = temp;
            if (M2C_FIELD(arg0, s32 *, 0) != M2C_FIELD(temp_a2, s32 *, 0)) {
                var_a3_2 += 1;
                goto block_31;
            }
            if (M2C_FIELD(arg0, s16 *, 4) != M2C_FIELD(temp_a2, s16 *, 4)) {
                var_a3_2 += 1;
block_31:
                var_s0 += 0x20;
                if (var_a3_2 >= 0x76CU) {
                    var_a1_2 = D_80059870;
                    var_a3_3 = 0;
loop_33:
                    if (M2C_FIELD(var_a1_2, s32 *, 0) != 0) {
                        var_a3_3 += 1;
                        goto block_40;
                    }
                    if (M2C_FIELD(var_a1_2, s16 *, 4) == 0) {
                    M2C_FIELD(var_a1_2, s32 *, 0) = (s32) M2C_FIELD(arg0, s32 *, 0);
                    M2C_FIELD(var_a1_2, void **, 8) = arg0;
                    M2C_FIELD(var_a1_2, u16 *, 0x18) = var_a3_3;
                    M2C_FIELD(var_a1_2, s16 *, 4) = (s16) (u16) M2C_FIELD(arg0, s16 *, 4);
                    return var_a1_2;
                }
                    else {
                        var_a3_3 += 1;
block_40:
                        var_a1_2 += 0x20;
                        if (var_a3_3 >= 0x76CU) {
                            return NULL;
                        }
                        goto loop_33;
                    }}
                goto loop_13;
            }
            var_a1_3 = 0;
            var_v1 = temp_a2;
do {
loop_20:
            if (M2C_FIELD(var_v1, s32 *, 8) != arg0) {
                var_a1_3 += 1;
                var_v1 += 4;
                if (var_a1_3 >= 4U) {
                    var_v1_2 = (void *)(var_s0); var_v1_2 = (void *)((char *)var_v1_2 + (s32)(D_80059870));
                    var_a1_4 = 0;
                    if (M2C_FIELD(var_v1_2, s32 *, 8) != 0) {
loop_26:
                        if (var_a1_4 < 4U) {
                            var_v1_2 += 4;
                            var_a1_4 += 1;
                            if (M2C_FIELD(var_v1_2, s32 *, 8) != 0) {
                                goto loop_26;
                            }
                        }
                    }
                    temp_a0 = (void *)(var_s0); temp_a0 = (void *)((char *)temp_a0 + (s32)(D_80059870));
                    M2C_FIELD((temp_a0 + ((var_a1_4 << 2))), void **, 8) = arg0;
                    temp_a1 = M2C_FIELD(M2C_FIELD(temp_a0, void **, 8), s32 *, 8);
                    if (temp_a1 != 0) {
                        func_8022F7D0(temp_a0, temp_a1, temp_a2, var_a3_2);
                    }
                    return D_80059870 + var_s0;
                }
                goto loop_20;
            }
} while (0);
            return temp_a2;
        }
        goto loop_1;
    }}
