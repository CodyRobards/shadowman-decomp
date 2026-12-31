/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64 -ffast-math, tried by autopilot */
f64 atan2_double_value(f64, f64); /* matched callee */
f64 asin(f64 arg0) {
    f64 temp_f14;
    f64 temp_f2;
    f64 temp_f2_2;
    f64 var_f0;

    temp_f2 = *(f64 *)0x1028A0;
    var_f0 = *(f64 *)0x1028A8;
    if (!(temp_f2 < fabs(arg0))) {
        temp_f2_2 = *(f64 *)0x1028B0;
        temp_f14 = sqrt(temp_f2 - (arg0 * arg0));
        if (temp_f14 == temp_f2_2) {
            var_f0 = *(f64 *)0x1028B8;
            if (!(temp_f2_2 < arg0)) {
                return *(f64 *)0x1028C0;
            }
            /* Duplicate return node #5. Try simplifying control flow for better match */
            return var_f0;
        }
        var_f0 = atan2_double_value(arg0, temp_f14);
        /* Duplicate return node #5. Try simplifying control flow for better match */
        return var_f0;
    }
    return var_f0;
}
