/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */
f32 func_8022EBE8(f32);                             /* extern */
f32 func_8022EC3C(f32);                             /* extern */
extern char D_8007E080[];
extern char D_8007E280[];
extern char D_8007E480[];

/* Warning: Gap in callee-saved word stack region.
 * Saved: [0x10, 0x14, 0x18, 0x1c, 0x20, 0x24, 0x28, 0x30, 0x34, 0x38, 0x3c, 0x48, 0x4c], gap at: 0x40. */
void func_802DB660(void) {
    f32 *temp_s0_2;
    f32 temp_f0;
    f32 temp_f22;
    f32 temp_f23;
    f32 temp_f25;
    f32 var_f0_2;
    f64 temp_f20;
    f64 var_f0;
    f64 var_f0_3;
    f64 var_f0_4;
    f64 var_f0_5;
    s32 temp_s0;
    s32 var_s1;
    u32 var_s2;

    var_s1 = 0;
    var_s2 = 0;
    do {
        temp_f20 = *(f64 *)0x2D7D60;
        temp_f23 = *(f32 *)0x2D7D68;
        temp_f22 = *(f32 *)0x2D7D6C;
        temp_f25 = *(f32 *)0x2D7D70;
loop_2:
        temp_s0 = (var_s2 * 4) + (var_s1 << 7);
        *(s32 *)(temp_s0 + D_8007E080) = 0;
        *(s32 *)(temp_s0 + D_8007E280) = func_8022EC3C(*(f32 *)0x2D7D74);
        temp_f0 = func_8022EBE8(*(f32 *)0x2D7D78);
        temp_s0_2 = temp_s0 + D_8007E480;
        *temp_s0_2 = temp_f0;
        if (temp_f0 < 0.0f) {
            var_f0 = (f64) var_s1;
            if (var_s1 < 0) {
                var_f0 += temp_f20;
            }
            if (temp_f23 < (f32) var_f0) {
                var_f0_2 = temp_f0 - temp_f22;
            } else {
                var_f0_3 = (f64) var_s1;
                if (var_s1 < 0) {
                    var_f0_3 += temp_f20;
                }
                var_f0_2 = temp_f0 - ((f32) var_f0_3 * temp_f25);
            }
        } else {
            var_f0_4 = (f64) var_s1;
            if (var_s1 < 0) {
                var_f0_4 += temp_f20;
            }
            if (temp_f23 < (f32) var_f0_4) {
                var_f0_2 = temp_f0 + temp_f22;
            } else {
                var_f0_5 = (f64) var_s1;
                if (var_s1 < 0) {
                    var_f0_5 += temp_f20;
                }
                var_f0_2 = temp_f0 + ((f32) var_f0_5 * temp_f25);
            }
        }
        var_s2 += 1;
        *temp_s0_2 = var_f0_2;
        if (var_s2 < 0x20U) {
            goto loop_2;
        }
        var_s1 += 1;
        var_s2 = 0;
    } while ((u32) var_s1 < 4U);
}
