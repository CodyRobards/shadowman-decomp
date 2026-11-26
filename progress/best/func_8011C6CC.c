/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */
s32 func_80118778();
extern char D_8002BF81[];
extern char D_8002C090[];

s32 func_8011C6CC(u8 *arg0, u8 **arg1, s32 arg2) {
    s32 temp_a1;
    s32 temp_v0;
    s32 var_s1;
    s32 var_s2;
    s32 var_s4;
    s32 var_v0;
    char *var_s0;
    u8 temp_v1;
    u8 temp_v1_2;
    u8 temp_v1_3;
    u8 var_a1;

    var_s0 = arg0;
    var_s2 = arg2;
    var_s4 = 1;
    if (*(*(u8 *)var_s0 + D_8002BF81) & 0x20) {
        do {
            var_s0 += 1;
        } while (*(*(u8 *)var_s0 + D_8002BF81) & 0x20);
    }
    temp_v1 = *(u8 *)var_s0;
    var_v0 = 0;
    if (temp_v1 != 0) {
        if (temp_v1 == 0x2B) {
            var_s0 += 1;
        }
        if (*(u8 *)var_s0 == 0x2D) {
            var_s0 += 1;
            var_s4 = -1;
        }
        var_s1 = 0;
        if (var_s2 == 0) {
            if (*(u8 *)var_s0 != 0x30) {
                var_s2 = 0xA;
            } else {
                var_s0 += 1;
                temp_v1_2 = *(u8 *)var_s0;
                if ((temp_v1_2 == 0x78) || (var_s2 = 8, (temp_v1_2 == 0x58))) {
                    var_s2 = 0x10;
                    var_s0 += 1;
                }
            }
        }
        if (*(u8 *)var_s0 != 0) {
loop_18:
            temp_v1_3 = *(u8 *)var_s0;
            if (*(s32 *)(temp_v1_3 + D_8002BF81) & 0xE) {
                var_a1 = temp_v1_3;
                var_s0 += 1;
                if ((u32) (temp_v1_3 - 0x41) < 0x1AU) {
                    var_a1 = temp_v1_3 + 0x20;
                }
                temp_v0 = func_80118778(D_8002C090, var_a1 & 0xFF);
                if (temp_v0 != 0) {
                    temp_a1 = (temp_v0 - (s32) &D_8002C090) & 0xFF;
                    if (temp_a1 < var_s2) {
                        if (((s32) (0x7FFFFFFF - temp_a1) / var_s2) < var_s1) {
                            var_v0 = 0x7FFFFFFF;
                            if (var_s4 != 1) {
                                return 0x80000000;
                            }
                            /* Duplicate return node #30. Try simplifying control flow for better match */
                            return var_v0;
                        }
                        var_s1 = (var_s1 * var_s2) + temp_a1;
                        if (*(u8 *)var_s0 == 0) {
                            goto block_27;
                        }
                        goto loop_18;
                    }
                }
                var_s0 -= 1;
                goto block_27;
            }
            goto block_27;
        }
block_27:
        if (arg1 != NULL) {
            *arg1 = var_s0;
        }
        var_v0 = var_s1 * var_s4;
        /* Duplicate return node #30. Try simplifying control flow for better match */
        return var_v0;
    }
    return var_v0;
}
