/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */
s16 func_80221788();                      /* extern */
s32 func_802217EC(u8 *, s16, s16, s32, f64, f64, s32, s32, s32, s32); /* extern */

/* Warning: Gap in callee-saved word stack region.
 * Saved: [0x30, 0x34, 0x38, 0x3c, 0x40, 0x44, 0x48, 0x4c, 0x58, 0x5c, 0x68, 0x6c], gap at: 0x50. */
void func_80221CE8(u8 *arg0, u8 *arg1, u32 arg2, s16 arg3, s32 arg4, u8 arg5, f32 arg6, f32 arg7) {
    f32 temp_fs0;
    s16 var_s3;
    u32 temp_s4;
    u32 var_s0;
    u8 *var_s1;
    u8 var_a3;

    var_s0 = arg2;
    var_s3 = arg3;
    temp_s4 = var_s0;
    if (arg4 & 1) {
        var_s0 = (u32) (0x140 - func_80221788()) >> 1;
    } else if (arg4 & 2) {
        var_s0 -= func_80221788(arg0, arg1);
    }
    var_a3 = *arg1;
    temp_fs0 = *(f32 *)0x200144;
    var_s1 = arg1 + 1;
    if (var_a3 != 0) {
        __repair_rows: {
            if (var_a3 == 0xA) {
                if (arg4 & 1) {
                    var_s0 = (u32) (0x140 - func_80221788(arg0, var_s1)) >> 1;
                } else if (arg4 & 2) {
                    var_s0 = temp_s4 - func_80221788(arg0, var_s1);
                } else {
                    var_s0 = temp_s4;
                }
                var_s3 += *arg0 & 0x7F;
            } else {
                var_s0 += func_802217EC(arg0, (s16) var_s0, var_s3, (var_a3 - 0x20) & 0xFF, (f64) arg7, (f64) temp_fs0, (s32) arg5, (s32) arg5, (s32) (u8) (s16) arg5, (s32) arg5);
            }
            var_a3 = *var_s1;
            var_s1 += 1;
        }
if (var_a3 != 0) goto __repair_rows;
    }
}
