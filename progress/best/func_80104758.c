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

s32 func_801046A0(s32, s32, s32, s32);              /* extern */
M2C_UNK func_801048A4(s32, s32);                    /* extern */
u32 func_80104A14(s32);                             /* extern */
M2C_UNK func_8010526C(s32, s32, u32);               /* extern */
extern s32 D_8004ADD8;
extern s32 D_8004ADE4;

void func_80104758(s32 arg0, s32 arg1) {
    s32 temp_s1;
    s32 var_s1;
    s32 var_s3;
    u32 temp_v0;
    u32 var_s0;

    var_s1 = arg0;
    var_s3 = arg1;
loop_1:
    temp_v0 = func_80104A14(var_s1);
    if (temp_v0 != 0x52415721) {
        if (temp_v0 <= 0x52415721U) {
            if (temp_v0 != 0x454E4421) {
                if (temp_v0 != 0x46494C4C) {

                } else {
                    func_801048A4(var_s1, var_s3);
                    var_s1 += 8;
                    var_s3 += 0x4000;
                }
                goto block_13;
            }
        } else {
            if ((temp_v0 == 0x524E4301) || (temp_v0 == 0x524E5801)) {
                var_s1 = func_801046A0(var_s1, D_8004ADD8, var_s3, D_8004ADE4);
                var_s3 += 0x4000;
            }
            goto block_13;
        }
    } else {
        var_s0 = func_80104A14(var_s1 + 4);
        temp_s1 = var_s1 + 8;
        if (var_s0 & 3) {
            do {
                var_s0 += 1;
            } while (var_s0 & 3);
        }
        func_8010526C(temp_s1, var_s3, var_s0);
        var_s1 = temp_s1 + var_s0;
block_13:
        if (temp_v0 != 0x454E4421) {
            goto loop_1;
        }
    }
}
