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

M2C_UNK func_8011BFB0(u8 *, M2C_UNK *);             /* extern */
s16 func_80221990(void *, u8 *, M2C_UNK *, s16 *);  /* extern */
M2C_UNK func_80221CE8(void *, u8 *, s16, s16, s32, M2C_UNK, f32, f32); /* extern */

void func_80221A50(void *arg0, u8 *arg1, s16 arg2, s16 arg3, u16 arg4, M2C_UNK arg5, f32 arg6, f32 arg7, s16 arg8) {
    u8 sp20;
    M2C_UNK sp120;
    s16 sp220;
    M2C_UNK *sp224;
    s16 temp_v0;
    s16 var_s0;
    s16 var_s2;
    u8 *var_s1;
    u8 *var_s3;
    u8 temp_a0;

    var_s3 = arg1;
    var_s2 = arg3;
    var_s0 = 0;
    var_s1 = &sp20;
    sp224 = &sp120;
loop_1:
    temp_a0 = *var_s3;
    if (temp_a0 == 0xA) {
block_10:
        if ((var_s0 << 0x10) != 0) {
            func_80221CE8(arg0, &sp20, arg2, var_s2, (s32) arg4, M2C_UNALIGNED32(arg5), arg6, arg7);
        }
        var_s1 = &sp20;
        var_s0 = 0;
        var_s3 += 1;
        var_s2 += M2C_FIELD(arg0, u8 *, 0) & 0x7F;
        goto loop_1;
    }
    if ((s32) temp_a0 >= 0xB) {
        if (temp_a0 != 0xD) {
            if (temp_a0 != 0x20) {
block_23:
                temp_v0 = func_80221990(arg0, var_s3, sp224, &sp220);
                if (arg8 < (var_s0 + temp_v0)) {
                    func_80221CE8(arg0, &sp20, arg2, var_s2, (s32) arg4, M2C_UNALIGNED32(arg5), arg6, arg7);
                    var_s1 = &sp20;
                    var_s0 = 0;
                    var_s2 += M2C_FIELD(arg0, u8 *, 0) & 0x7F;
                }
                func_8011BFB0(var_s1, sp224);
                var_s0 += temp_v0;
                var_s1 += sp220;
                var_s3 += sp220;
            } else if (var_s0 == 0) {
                var_s3 += 1;
            } else {
                if (arg8 < (var_s0 + M2C_FIELD(arg0, u8 *, 1) + 1)) {
                    func_80221CE8(arg0, &sp20, arg2, var_s2, (s32) arg4, M2C_UNALIGNED32(arg5), arg6, arg7);
                    var_s1 = &sp20;
                    var_s0 = 0;
                    var_s2 += M2C_FIELD(arg0, u8 *, 0) & 0x7F;
                } else {
                    *var_s1 = temp_a0;
                    var_s1 += 1;
                    *var_s1 = 0;
                    var_s0 += M2C_FIELD(arg0, u8 *, 1) + 1;
                }
                var_s3 += 1;
            }
        } else {
            goto block_10;
        }
        goto loop_1;
    }
    if (temp_a0 != 0) {
        goto block_23;
    }
    if ((var_s0 << 0x10) != 0) {
        func_80221CE8(arg0, &sp20, arg2, var_s2, (s32) arg4, M2C_UNALIGNED32(arg5), arg6, arg7);
    }
}
