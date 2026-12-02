/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */
f64 func_8011C4D0(void);                             /* extern */
f64 func_8011C5E0();                                /* extern */

f64 func_8011C350(f64 arg0, f64 arg1) {
    f64 temp_f0;
    f64 temp_f0_2;
    f64 temp_f0_3;
    f64 temp_f20;
    f64 temp_f2;
    f64 temp_f4;
    f64 temp_f6;
    f64 temp_f6_2;
    f64 temp_f8;
    f64 var_f0;
    f64 var_f12;
    f64 var_f20;
    s32 temp_f7;
    s32 var_condition_bit;

    var_f12 = arg0;
    temp_f0 = *(f64 *)0x102B40;
    temp_f7 = (s32) arg1;
    if ((var_f12 != temp_f0) && (arg1 == temp_f0)) {
        return *(f64 *)0x102B48;
    }
    temp_f6 = *(f64 *)0x102B50;
    var_f0 = temp_f6;
    if (var_f12 != temp_f6) {
        if (var_f12 < temp_f6) {
            do { do { do { temp_f0_2 = (f64) temp_f7; } while (0); } while (0); } while (0);
            var_condition_bit = arg1 == temp_f0_2;
            if (arg1 != temp_f0_2) {
                return temp_f6;
            }
            goto block_8;
        }
        var_condition_bit = arg1 == (f64) temp_f7;
block_8:
        if (!var_condition_bit) {
            var_f12 = func_8011C4D0();
            goto block_18;
        }
        temp_f8 = *(f64 *)0x102B58;
        if (temp_f8 < arg1) {
            temp_f2 = *(f64 *)0x102B60;
            temp_f20 = arg1 - temp_f2;
            var_f20 = temp_f20 - temp_f2;
            temp_f6_2 = var_f12;
            if (temp_f20 != temp_f8) {
                do { do {
                    var_f12 *= temp_f6_2;
                    var_f20 -= temp_f2;
                } while (var_f20 != temp_f8); } while (0);
                return var_f12;
            }
            goto block_18;
        }
        temp_f20 = *(f64 *)0x102B68;
        temp_f4 = temp_f20;
        temp_f2 = arg1 + temp_f20;
        if (arg1 != temp_f8) {
            do {
                temp_f0_3 = temp_f2;
                temp_f2 += temp_f4;
                temp_f20 /= var_f12;
            } while (temp_f0_3 != temp_f8);
        }
        var_f12 = temp_f20;
block_18:
        var_f0 = var_f12;
        /* Duplicate return node #19. Try simplifying control flow for better match */
        return var_f0;
    }
    return var_f0;
}
