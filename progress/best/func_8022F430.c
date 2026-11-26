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

void *func_801043F8(s32, M2C_UNK, M2C_UNK);         /* extern */
M2C_UNK func_8022F60C();                            /* extern */
extern s16 D_2021A0;
extern s16 D_2021F4;
extern u32 D_80000318;
extern M2C_UNK D_8003A4F4;
extern M2C_UNK D_8004AE48;
extern void *D_80059870;
extern void *D_80059874;
extern void *D_80059878;
extern u16 D_80059880;

void func_8022F430(void) {
    s16 *var_a0_2;
    s16 *var_t0;
    s16 temp_a2;
    s16 var_v1_2;
    s32 var_a3;
    u16 var_v0;
    u32 var_a0;
    u32 var_a0_3;
    u32 var_a0_4;
    void *var_a1;
    void *var_a1_2;
    void *var_v1;
    void *var_v1_3;

    func_8022F60C();
    if ((u32) D_80000318 > 0x400000U) {
        var_v0 = 0x600;
    } else {
        var_v0 = 0x300;
    }
    D_80059880 = var_v0;
    D_80059874 = func_801043F8(D_80059880 * 8, 3, 0);
    D_80059878 = func_801043F8(D_80059880 << 8, 3, 0);
    var_a0 = 0;
    var_a1 = D_80059878;
    D_80059870 = func_801043F8(0xED80, 3, 0);
    if (D_80059880 != 0) {
        var_v1 = D_80059874;
        __repair_rows: {
            M2C_FIELD(var_v1, M2C_UNK **, 4) = var_a1;
            var_a1 += 0x100;
            M2C_FIELD(var_v1, s16 *, 0) = 0xFFFF;
            M2C_FIELD(var_v1, s16 *, 2) = 0;
            var_a0 += 1;
            var_v1 += 8;
        }
if (var_a0 < (u16) D_80059880) goto __repair_rows;
    }
    if ((u32) D_80000318 > 0x400000U) {
        var_a0_2 = &D_2021A0;
    } else {
        var_a0_2 = &D_2021F4;
    }
    if (*var_a0_2 != -1) {
        var_t0 = var_a0_2;
        var_v1_2 = *var_t0;
        do {
            var_t0 += 2;
            var_a3 = 0;
            var_a0_3 = 0;
            var_a1_2 = D_80059870;
            temp_a2 = M2C_FIELD(((var_v1_2 * 0x38) + &D_8003A4F4), s16 *, 0x2C);
loop_12:
            if (M2C_FIELD(var_a1_2, s32 *, 0) != &D_8004AE48) {
                var_a0_3 += 1;
                goto block_19;
            }
            if (M2C_FIELD(var_a1_2, s16 *, 4) != temp_a2) {
                var_a0_3 += 1;
block_19:
                var_a1_2 += 0x20;
                if (var_a0_3 < 0x76CU) {
                    goto loop_12;
                }
            } else {
                var_a3 = 1;
            }
            var_v1_3 = D_80059870;
            if (var_a3 == 0) {
                var_a0_4 = 0;
loop_22:
                if (M2C_FIELD(var_v1_3, M2C_UNK **, 0) != NULL) {
                    var_a0_4 += 1;
                    goto block_29;
                }
                if (M2C_FIELD(var_v1_3, s16 *, 4) != 0) {
                    var_a0_4 += 1;
block_29:
                    var_v1_3 += 0x20;
                    if (var_a0_4 < 0x76CU) {
                        goto loop_22;
                    }
                } else {
                    M2C_FIELD(var_v1_3, M2C_UNK **, 0) = &D_8004AE48;
                    M2C_FIELD(var_v1_3, s16 *, 4) = temp_a2;
                    M2C_FIELD(var_v1_3, s16 *, 6) = 4;
                }
            }
            var_v1_2 = *var_t0;
        } while (var_v1_2 != -1);
    }
}
