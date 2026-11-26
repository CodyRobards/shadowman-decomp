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

M2C_UNK func_80107D8C(M2C_UNK, s16, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK func_802430C4();                            /* extern */
M2C_UNK func_80243130();                            /* extern */
M2C_UNK func_80245614(void *);                      /* extern */
s32 func_80245684(void *);                          /* extern */
extern M2C_UNK D_20289C;
extern s32 D_8002D4A8;
extern s32 D_8002D4AC;
extern s32 D_80074BB0;

s32 func_80243F34(void *arg0) {
    s32 sp10;
    s32 sp14;
    s32 sp18;
    s32 sp1C;
    s32 *var_s0;
    s32 temp_v1;
    s32 temp_v1_2;
    s32 temp_v1_3;
    s32 var_a0;
    s32 var_s1;

    sp10 = M2C_FIELD(&D_20289C, s32 *, 0);
    sp14 = M2C_FIELD(&D_20289C, s32 *, 4);
    sp18 = M2C_FIELD(&D_20289C, s32 *, 8);
    sp1C = M2C_FIELD(&D_20289C, s32 *, 0xC);
    if (D_80074BB0 == 9) {
        var_s0 = &D_8002D4A8;
        var_s1 = 0;
    } else {
        var_s0 = &D_8002D4AC;
        var_s1 = 1;
    }
    temp_v1 = M2C_FIELD(arg0, s32 *, 8);
    if (temp_v1 != 1) {
        if ((temp_v1 != 0) && (temp_v1 != 2)) {
            if (temp_v1 != 3) {

            } else {
                func_80245614(arg0);
            }
        }
    } else if (func_80245684(arg0) != 0) {
        temp_v1_2 = *var_s0;
        temp_v1_3 = temp_v1_2 + 1;
        if (temp_v1_2 < 5) {
            *var_s0 = temp_v1_3;
            var_a0 = var_s1 * 8;
            if (temp_v1_3 == 5) {
                var_a0 += 4;
            }
            func_80107D8C(0, (s16) M2C_FIELD((&sp10 + var_a0), u16 *, 2), 1, 0x7F);
            if (D_80074BB0 == 9) {
                func_802430C4();
            } else {
                func_80243130();
            }
        }
        M2C_FIELD(arg0, s32 *, 8) = 3;
    }
    return 1;
}
