/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */
f32 func_8011BA50(f32, f32);                        /* extern */
extern u16 D_80000324;
extern s8 D_80059540;

/* Warning: Gap in callee-saved word stack region.
 * Saved: [0x10, 0x14, 0x18, 0x1c, 0x20, 0x30, 0x34, 0x38, 0x3c, 0x40, 0x44, 0x50, 0x54, 0x60, 0x64], gap at: 0x24. */
void func_80227B4C(void) {
    int flag;
    f32 temp_f0;
    f32 temp_f21;
    f32 temp_f22;
    f32 temp_f24;
    f32 temp_f25;
    f32 temp_f26;
    f32 temp_f27;
    f32 var_f0_2;
    f64 temp_f28;
    f64 var_f0;
    f64 var_f12;
    f64 var_f12_2;
    s8 *var_s1;
    s32 var_v0;
    u32 var_s0;
    unsigned int temp;

    temp_f25 = *(f32 *)0x200EA0;
    var_s1 = &D_80059540;
    temp_f28 = *(f64 *)0x200EA8;
    temp_f21 = *(f32 *)0x200EB0;
    temp_f22 = *(f32 *)0x200EB8;
    temp_f27 = *(f32 *)0x200EBC;
    temp_f26 = *(f32 *)0x200EC0;
    var_s0 = 0;
    temp_f24 = *(f32 *)0x200EC4 - ((f32) D_80000324 * *(f32 *)0x200EB4);
    do {
        if (var_s0 < 5U) {
            var_f0 = (f64) (s32) var_s0;
            flag = (s32) var_s0 < 0;
            if (flag) {
                var_f0 += temp_f28;
            }
            var_f0_2 = temp_f24 * temp_f25 * (f32) var_f0;
            var_f0_2 *= temp_f21;
            if (!(var_f0_2 <= temp_f21)) {
                var_f0_2 = temp_f21;
            }
            if (temp_f22 > var_f0_2) {
                *var_s1 = (s8) (s32) var_f0_2;
            } else {
                temp = (s32) (var_f0_2 - temp_f22) | 0x80000000;
                *var_s1 = temp;
            }
        } else {
            var_f12 = (f64) (s32) var_s0;
            if ((s32) var_s0 < 0) {
                var_f12 += temp_f28;
            }
            var_f0_2 = temp_f24 * *(f32 *)0x200EC8;
            var_v0 = 0xFF;
            if ((((func_8011BA50((f32) var_f12 * temp_f25, var_f0_2) * temp_f27) - temp_f26) * temp_f21) < temp_f21) {
                var_f12_2 = (f64) (s32) var_s0;
                if ((s32) var_s0 < 0) {
                    var_f12_2 += temp_f28;
                }
                temp_f0 = ((func_8011BA50((f32) var_f12_2 * temp_f25, var_f0_2) * temp_f27) - temp_f26) * temp_f21;
                if (temp_f22 <= temp_f0) {
                    flag = (s32) (temp_f0 - temp_f22) | 0x80000000;
                    var_v0 = flag;
                    goto block_21;
                }
                *var_s1 = (s8) (s32) temp_f0;
            } else {
block_21:
                *var_s1 = var_v0;
            }
        }
        var_s0 += 1;
        var_s1 += 1;
    } while (var_s0 < 0x100U);
}
