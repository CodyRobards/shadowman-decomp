/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */
f64 func_8011B910(f64 arg0) {
    f64 temp_f12;
    f64 temp_f12_2;
    f64 temp_f2;
    f64 var_f0;
    s32 temp_f4;

    var_f0 = *(f64 *)0x1029B0;
    if (*(f64 *)0x1029A8 <= arg0) {
        var_f0 = *(f64 *)0x1029B8;
    }
    temp_f4 = (s32) ((arg0 * *(f64 *)0x1029A0) + var_f0);
    temp_f12_2 = arg0 - (f64) ((f32) temp_f4 * *(f32 *)0x1029C0);
    temp_f2 = temp_f12_2 * temp_f12_2;
    temp_f12 = (*(f64 *)0x102A08 - (temp_f2 * *(f64 *)0x102A00)) + (temp_f2 * temp_f2 * ((temp_f2 * ((temp_f2 * ((temp_f2 * ((temp_f2 * ((temp_f2 * ((temp_f2 * *(f64 *)0x1029C8) + *(f64 *)0x1029D0)) + *(f64 *)0x1029D8)) + *(f64 *)0x1029E0)) + *(f64 *)0x1029E8)) + *(f64 *)0x1029F0)) + *(f64 *)0x1029F8));
    if (!(temp_f4 & 1)) {
        return temp_f12;
    }
    return -temp_f12;
}
