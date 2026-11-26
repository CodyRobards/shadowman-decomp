/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */
void func_8011BCC4(f32 arg0) {
    f32 unset_f0;
    f32 temp_fv0;
    f32 temp_fv0f;
    f32 temp_fv0f_2;
    f32 temp_fv1f;
    f32 var_fa0;
    f32 var_ft0;
    f32 var_fv0;
    f32 var_fv1;
    s32 var_v0;

    var_fa0 = arg0;
    if (!(var_fa0 < unset_f0) && (var_fa0 != unset_f0)) {
        temp_fv0f = *(f32 *)0x102A40;
        var_fv1 = unset_f0;
        if (temp_fv0f <= var_fa0) {
            do {
                var_fa0 *= *(f32 *)0x102A44;
                var_fv1 += *(f32 *)0x102A48;
            } while (temp_fv0f <= var_fa0);
        }
        var_fv0 = *(f32 *)0x102A4C;
        if (var_fa0 < var_fv0) {
            do {
                var_fa0 *= 2.0f;
                var_fv1 -= *(f32 *)0x102A50;
            } while (var_fa0 < var_fv0);
            var_fv0 = *(f32 *)0x102A54;
        }
        temp_fv1f = (var_fa0 - var_fv0) / (var_fa0 + var_fv0);
        var_ft0 = 2.0f * temp_fv1f;
        var_v0 = 1;
        do {
            temp_fv0 = var_ft0 / (f32) var_v0;
            var_ft0 *= temp_fv1f * temp_fv1f;
            temp_fv0f_2 = var_fv1;
            var_fv1 += temp_fv0;
            var_v0 += 2;
        } while (var_fv1 != temp_fv0f_2);
    }
}
