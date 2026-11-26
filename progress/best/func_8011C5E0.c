/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */
f64 func_8011C5E0(f64 arg0) {
    f64 temp_f0;
    f64 temp_f6;
    f64 temp_f6_2;
    f64 temp_f8;
    f64 var_f0;
    f64 var_f0_2;
    f64 var_f12;
    f64 var_f2;
    f64 var_f4;
    s32 var_v0;

    var_f12 = arg0;
    var_f0 = *(f64 *)0x102BC0;
    if (!(var_f12 < var_f0) && (var_f12 != var_f0)) {
        temp_f6 = *(f64 *)0x102BC8;
        var_f2 = var_f0;
        if (temp_f6 <= var_f12) {
            do {
                var_f12 *= *(f64 *)0x102BD0;
                var_f2 += *(f64 *)0x102BD8;
            } while (temp_f6 <= var_f12);
        }
        var_f0_2 = *(f64 *)0x102BE0;
        if (var_f12 < var_f0_2) {
            do {
                var_f12 *= 2.0;
                var_f2 -= *(f64 *)0x102BE8;
            } while (var_f12 < var_f0_2);
            var_f0_2 = *(f64 *)0x102BF0;
        }
        temp_f8 = (var_f12 - var_f0_2) / (var_f12 + var_f0_2);
        var_f4 = 2.0 * temp_f8;
        var_v0 = 1;
        do {
            temp_f0 = var_f4 / (f64) var_v0;
            var_f4 *= temp_f8 * temp_f8;
            temp_f6_2 = var_f2;
            var_f2 += temp_f0;
            var_v0 += 2;
        } while (var_f2 != temp_f6_2);
        var_f0 = var_f2;
    }
    return var_f0;
}
