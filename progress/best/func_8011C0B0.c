/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */
f64 func_8011C350(f64, f64, s32 *, u8 **);      /* extern */
extern char D_8002BF81[];

f64 func_8011C0B0(u8 *arg0, u8 **arg1) {
    f64 temp_f14;
    f64 temp_f2;
    f64 temp_f4;
    f64 temp_f8;
    f64 var_f14;
    f64 var_f14_2;
    f64 var_f20;
    f64 var_f20_2;
    f64 var_f22;
    f64 var_f22_2;
    f64 var_f6;
    s32 temp_v0;
    u8 **temp_s1;
    u8 **var_a1;
    char *var_s0;
    u8 temp_v1;
    u8 temp_v1_2;
    u8 var_v1;
    u8 var_v1_2;
    u8 var_v1_3;

    var_a1 = arg1;
    var_s0 = arg0;
    var_f22 = *(f64 *)0x102AD8;
    var_f14 = *(f64 *)0x102AE0;
    temp_s1 = var_a1;
    if (*(*(u8 *)var_s0 + D_8002BF81) & 0x20) {
        do {
            var_s0 += 1;
        } while (*(*(u8 *)var_s0 + D_8002BF81) & 0x20);
    }
    temp_v1 = *(u8 *)var_s0;
    if (temp_v1 == 0) {
        return *(f64 *)0x102AE8;
    }
    if (temp_v1 == 0x2B) {
        var_s0 += 1;
    }
    if (*(u8 *)var_s0 == 0x2D) {
        var_s0 += 1;
        var_f22 = *(f64 *)0x102AF0;
    }
    var_v1 = *(u8 *)var_s0;
    var_f20_2 = *(f64 *)0x102AF8;
    if (var_v1 != 0) {
        var_a1 = (u8 **)0x2E;
        temp_f2 = var_f20_2;
        temp_f4 = *(f64 *)0x102AD0;
        temp_f8 = *(f64 *)0x102B08;
loop_11:
        if (var_v1 == 0x2E) {
            if (var_f14 == temp_f2) {
                var_f14 = *(f64 *)0x102B10;
                var_s0 += 1;
                goto block_22;
            }
            goto block_23;
        }
        var_v1_2 = *(u8 *)var_s0;
        if (*(s32 *)(var_v1_2 + D_8002BF81) & 2) {
            temp_v0 = var_v1_2 - 0x30;
            if (var_f14 != temp_f2) {
                var_f6 = (f64) temp_v0 / var_f14;
            } else {
                var_f6 = (f64) temp_v0;
            }
            var_s0 += 1;
            if (!(((temp_f4 - var_f6) * *(f64 *)0x102B00) < var_f20_2)) {
                if (var_f14 != temp_f2) {
                    var_f14 *= temp_f8;
                    var_f20_2 += var_f6;
                } else {
                    var_f20_2 = (var_f20_2 * temp_f8) + var_f6;
                }
block_22:
                var_v1 = *(u8 *)var_s0;
                if (var_v1 == 0) {
                    goto block_23;
                }
                goto loop_11;
            }
            return temp_f4;
        }
        goto block_24;
    }
block_23:
    var_v1_2 = *(u8 *)var_s0;
block_24:
    var_f20 = var_f20_2 * var_f22;
    if ((var_v1_2 == 0x45) || (var_v1_2 == 0x65)) {
        var_s0 += 1;
        var_f14_2 = *(f64 *)0x102B18;
        var_v1_3 = *(u8 *)var_s0;
        var_f22_2 = var_f14_2;
        if (var_v1_3 == 0x2B) {
            var_s0 += 1;
            var_v1_3 = *(u8 *)var_s0;
        }
        if (var_v1_3 == 0x2D) {
            var_s0 += 1;
            var_f22_2 = *(f64 *)0x102B20;
        }
        if (*(u8 *)var_s0 != 0) {
loop_32:
            temp_v1_2 = *(u8 *)var_s0;
            if (*(s32 *)(temp_v1_2 + D_8002BF81) & 2) {
                var_s0 += 1;
                var_f14_2 = (var_f14_2 * *(f64 *)0x102B28) + (f64) (temp_v1_2 - 0x30);
                if (*(u8 *)var_s0 != 0) {
                    goto loop_32;
                }
            }
        }
        temp_f14 = func_8011C350(*(f64 *)0x102B30, var_f14_2, D_8002BF81, var_a1);
        if (var_f22_2 != *(f64 *)0x102B38) {
            var_f20 /= temp_f14;
        } else {
            var_f20 *= temp_f14;
        }
    }
    if (temp_s1 != NULL) {
        *temp_s1 = var_s0;
    }
    return var_f20;
}
