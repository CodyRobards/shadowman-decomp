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

s32 *func_80103878(s32, M2C_UNK, M2C_UNK);          /* extern */
u32 func_80104A14(s32);                             /* extern */
extern s32 *D_8004ADE0;

typedef struct { unsigned char pad[12]; int value; } __repair_field_C;
void func_80105074(s32 *arg0, s32 arg1, void *arg2) {
    int flag;
    s32 * __repair_hoisted;

    u32 sp10;
    s32 temp_a0;
    s32 temp_s0;
    s32 temp_v0_2;
    s32 temp_v0_3;
    s32 var_s1;
    s32 var_s2;
    u32 temp_s0_2;
    u32 temp_v0;
u32 __repair_result_temp_v0;

    temp_s0 = arg1 * 0xC;
    var_s2 = func_80104A14(*arg0 + temp_s0);
    temp_a0 = *arg0;
    var_s2 += temp_a0;
    __repair_result_temp_v0 = func_80104A14(*arg0 + temp_s0 + 4);
    temp_s0_2 = __repair_result_temp_v0 + 0x4000;
    __repair_hoisted = M2C_FIELD(arg2, s32 **, 0x14);
    if (func_80104A14(var_s2) == 0x52415721) {
        M2C_FIELD(arg2, s32 **, 0x14) = NULL;
        M2C_FIELD(arg2, s32 *, 0x18) = 1;
        if (((__repair_field_C *)arg2)->value & 2) {
            do { M2C_FIELD(arg2, s32 **, 0x14) = func_80103878(4, 3, 0); } while (0);
        } else {
            M2C_FIELD(arg2, s32 **, 0x14) = (s32 *) D_8004ADE0;
        }
        *M2C_FIELD(arg2, s32 **, 0x14) = var_s2;
        return;
    }
    if (((__repair_field_C *)arg2)->value & 2) {
        M2C_FIELD(arg2, s32 **, 0x14) = func_80103878(((u32) (__repair_result_temp_v0 + 0x4000) >> 0xE) * 4, 3, 0);
    } else {
        M2C_FIELD(arg2, s32 **, 0x14) = (s32 *) D_8004ADE0;
    }
    /*__repair_loop_weight*/do {do {do { do { var_s1 = 0; } while (0); } while (0);} while (0);} while (0);
    sp10 = 0x524E4302;
    for (;;) {
        temp_v0 = func_80104A14(var_s2);
        if (sp10 >= temp_v0) {
            int flag_a1;
            flag_a1 = temp_v0 < 0x524E4301U;
            if (flag_a1) {
                if (temp_v0 != 0x454E4421) {
                    if (temp_v0 != 0x46494C4C) {
do { temp_v0_2 = var_s1 * 4; } while (0);

                    } else {
                        do { var_s1 += 1; } while (0);
                        M2C_FIELD(arg2, s32 **, 0x14)[var_s1 - 1] = var_s2;
                        var_s2 += 8;
                    }
                    goto block_18;
                }
            } else {
                goto block_16;
            }
        } else {
            if ((temp_v0 <= 0x524E5802U)) {
                if ((temp_v0 >= 0x524E5801U)) {
    block_16:
                    flag = var_s1 * 4;
                    temp_v0_3 = flag;
                    do { var_s1 += 1; } while (0);
                    *(temp_v0_3 + M2C_FIELD(arg2, s32 **, 0x14)) = var_s2;
                    var_s2 += ((u32) (func_80104A14(var_s2 + 8) + 0x19) >> 3) * 8;
                }
            }
block_18:
            if (temp_v0 != 0x454E4421) {
                continue;
            }
        }
        break;
    }
}
