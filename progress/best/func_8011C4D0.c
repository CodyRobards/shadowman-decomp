/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */
f64 func_8011C4D0(f64 arg0) {
    f64 temp_f0;
    f64 temp_f0_2;
    f64 temp_f8;
    f64 var_f0;
    f64 var_f2;
    f64 var_f6;
    s32 var_v0;
    s32 var_v1;

    temp_f8 = fabs(arg0);
    if (temp_f8 < *(f64 *)0x102B78) {
        var_f0 = *(f64 *)0x102B80;
        /* Duplicate return node #2. Try simplifying control flow for better match */
        return var_f0;
    }
    var_v1 = (s32) (temp_f8 * *(f64 *)0x102B88);
    if (var_v1 < 0x401) {
        var_v0 = 1;
        var_f6 = *(f64 *)0x102BA0;
        var_f2 = var_f6;
        do {
            var_f2 *= (temp_f8 - (f64) ((f32) var_v1 * *(f32 *)0x102B98)) / (f64) var_v0;
            temp_f0_2 = var_f6;
            var_f6 += var_f2;
            var_v0 += 1;
        } while (var_f6 != temp_f0_2);
        if (var_v1 != 0) {
            do {
                var_v1 -= 1;
                var_f6 *= 2.0;
            } while (var_v1 != 0);
        }
        if (*(f64 *)0x102BA8 <= arg0) {
            var_f0 = var_f6;
            return var_f0;
        }
        return *(f64 *)0x102BB0 / var_f6;
    }
    temp_f0 = *(f64 *)0x102B90;
    if (temp_f0 <= arg0) {
        return *(f64 *)0x102B70;
    }
    return temp_f0;
}
