/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */
f64 func_8011B670(f64 arg0, f64 arg1) {
    f64 temp_f0;
    f64 temp_f0_2;
    f64 temp_f0_3;
    f64 temp_f4;
    f64 temp_f6;
    f64 temp_f6_2;
    f64 temp_f8;
    f64 var_f0;
    f64 var_f2;
    f64 var_f2_2;
    f64 var_f8;
    s32 var_v0;
    s32 var_v1;

    var_f0 = *(f64 *)0x1028D0;
    if ((arg1 != var_f0) || (arg0 != var_f0)) {
        temp_f6 = *(f64 *)0x1028D8;
        if (arg1 != temp_f6) {
            temp_f4 = arg0 / arg1;
            temp_f8 = *(f64 *)0x1028F0;
            var_f2_2 = temp_f4;
            if (!(fabs(temp_f4) <= temp_f8)) {
                var_f2_2 = temp_f8 / var_f2_2;
            }
            var_f8 = temp_f6;
            var_v0 = 0xE;
            var_v1 = 0x1D;
            do {
                temp_f6_2 = (f64) (var_v0 * var_v0) * var_f2_2 * var_f2_2;
                temp_f0 = (f64) var_v1 + var_f8;
                var_v1 -= 2;
                var_v0 -= 1;
                var_f8 = temp_f6_2 / temp_f0;
            } while (var_v0 > 0);
            temp_f0_2 = *(f64 *)0x1028F8;
            var_f2 = var_f2_2 / (var_f8 + temp_f0_2);
            if (temp_f0_2 < temp_f4) {
                var_f2 = *(f64 *)0x102900 - var_f2;
            }
            if (temp_f4 < *(f64 *)0x102908) {
                var_f2 = *(f64 *)0x102910 - var_f2;
            }
            temp_f0_3 = *(f64 *)0x102918;
            if (temp_f0_3 < arg1) {
                return var_f2;
            }
            if (!(temp_f0_3 < arg0)) {
                return var_f2 - *(f64 *)0x102920;
            }
            var_f0 = var_f2 + *(f64 *)0x102928;
            /* Duplicate return node #20. Try simplifying control flow for better match */
            return var_f0;
        }
        var_f0 = *(f64 *)0x1028E0;
        if (!(temp_f6 < arg0)) {
            return *(f64 *)0x1028E8;
        }
        /* Duplicate return node #20. Try simplifying control flow for better match */
        return var_f0;
    }
    return var_f0;
}
