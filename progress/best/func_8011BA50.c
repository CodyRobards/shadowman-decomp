f32 func_8011BBC0(f32);
f32 func_8011BCC0();
f32 func_8011BA50(f32 arg0, f32 arg1) {
    f32 __repair_pin_0;
    f32 temp_f0;
    f32 temp_f20;
    f32 temp_f2;
    f32 temp_f4;
    f32 temp_f6;
    f32 var_f0;
    f32 var_f12;
    f32 var_f20;
    f32 var_f20_2;
    f32 var_f6;
    s32 temp_f5;
    var_f12 = arg0;
    temp_f5 = (s32)arg1;
    if ((var_f12 != 0.0f) && (arg1 == 0.0f)) return *(f32 *)0x102A10;
    var_f0 = 0.0f;
    if (var_f12 != 0.0f) {
        if (!(var_f12 < 0.0f)) goto block_11;
        if (arg1 == (f32)temp_f5) {
block_11:
            if ((f64)arg1 != (f64)temp_f5) {
                var_f12 = func_8011BBC0(arg1 * func_8011BCC0());
                goto block_21;
            }
            if (arg1 > 0.0f) {
                temp_f2 = *(f32 *)0x102A14;
                temp_f20 = arg1 - temp_f2;
                var_f20 = temp_f20;
                var_f20 -= temp_f2;
                temp_f6 = var_f12;
                if (temp_f20 != 0.0f) {
                    loop_0: { var_f12 *= temp_f6; var_f20 -= temp_f2; } if (var_f20 != (__repair_pin_0 = 0.0f)) { goto loop_0; }
                    return var_f12;
                }
                goto block_21;
            }
            var_f6 = *(f32 *)0x102A18;
            temp_f4 = var_f6;
            var_f20_2 = arg1 + var_f6;
            if (arg1 != 0.0f) {
                do { temp_f0 = var_f20_2; var_f20_2 += temp_f4; var_f6 /= var_f12; } while (temp_f0 != (__repair_pin_0 = 0.0f));
            }
            var_f12 = var_f6;
block_21:
            var_f0 = var_f12;
            return var_f0;
        }
        return 0.0f;
    }
    return var_f0;
}
