/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */
f64 func_80112040(f64 arg0, s32 *arg2) {
    f64 temp_f0;
    f64 temp_f0_2;
    f64 var_f4;

    *arg2 = 0;
    if (arg0 == *(f64 *)0x1022F0) {
        return arg0;
    }
    temp_f0 = *(f64 *)0x1022F8;
    var_f4 = fabs(arg0);
    if (temp_f0 <= var_f4) {
        __repair_rows: {
            var_f4 *= *(f64 *)0x102300;
            *arg2 += 1;
        }
if (temp_f0 <= var_f4) goto __repair_rows;
    }
    temp_f0_2 = *(f64 *)0x102308;
    if (var_f4 < temp_f0_2) {
        do {
            var_f4 *= 2.0;
            *arg2 -= 1;
        } while (var_f4 < temp_f0_2);
    }
    if (!(*(f64 *)0x102310 < arg0)) {
        var_f4 = -var_f4;
    }
    return var_f4;
}
