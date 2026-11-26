/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */
f64 func_8011BDB0(f64 arg0) {
    f64 temp_f2;
    f64 var_f0;
    f64 var_f12;
    s32 temp_f5;

    var_f0 = *(f64 *)0x102A70;
    if (*(f64 *)0x102A60 <= arg0) {
        var_f0 = *(f64 *)0x102A78;
    }
    temp_f5 = (s32) ((arg0 * *(f64 *)0x102A68) + var_f0);
    var_f12 = arg0 - (f64) ((f32) temp_f5 * *(f32 *)0x102A80);
    if (*(f64 *)0x102A88 < fabs(var_f12)) {
        temp_f2 = var_f12 * var_f12;
        var_f12 += var_f12 * (temp_f2 * ((temp_f2 * ((temp_f2 * ((temp_f2 * ((temp_f2 * ((temp_f2 * ((temp_f2 * ((temp_f2 * *(f64 *)0x102A90) + *(f64 *)0x102A98)) + *(f64 *)0x102AA0)) + *(f64 *)0x102AA8)) + *(f64 *)0x102AB0)) + *(f64 *)0x102AB8)) + *(f64 *)0x102AC0)) + *(f64 *)0x102AC8));
    }
    if (temp_f5 & 1) {
        return -var_f12;
    }
    return var_f12;
}
