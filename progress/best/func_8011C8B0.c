/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */
s32 func_80118778();
extern char D_8002BF81[];
extern char D_8002C0C0[];

u32 func_8011C8B0(u8 *arg0, u8 **arg1, s32 arg2) {
    s32 temp_a1;
    s32 temp_v0;
    s32 var_s2;
    u32 var_s1;
    u32 var_v0;
    char *var_s0;
    u8 temp_v1;
    u8 temp_v1_2;
    u8 temp_v1_3;
    u8 temp_v1_4;
    u8 var_a1;

    var_s0 = arg0;
    var_s2 = arg2;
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
        temp_v1_2 = *(u8 *)var_s0;
        var_v0 = 0;
        if (temp_v1_2 != 0x2D) {
            var_s1 = 0;
            if (var_s2 == 0) {
                if (temp_v1_2 != 0x30) {
                    var_s2 = 0xA;
                } else {
                    var_s0 += 1;
                    temp_v1_3 = *(u8 *)var_s0;
                    if ((temp_v1_3 == 0x78) || (var_s2 = 8, (temp_v1_3 == 0x58))) {
                        var_s2 = 0x10;
                        var_s0 += 1;
                    }
                }
            }
            if (*(u8 *)var_s0 != 0) {
loop_17:
                temp_v1_4 = *(u8 *)var_s0;
                if (*(s32 *)(temp_v1_4 + D_8002BF81) & 0xE) {
                    var_a1 = temp_v1_4;
                    var_s0 += 1;
                    if ((u32) (temp_v1_4 - 0x41) < 0x1AU) {
                        var_a1 = temp_v1_4 + 0x20;
                    }
                    temp_v0 = func_80118778(D_8002C0C0, var_a1 & 0xFF);
                    if (temp_v0 != 0) {
                        temp_a1 = (temp_v0 - (s32) &D_8002C0C0) & 0xFF;
                        if (temp_a1 < var_s2) {
                            if ((u32) ((u32) ~temp_a1 / (u32) var_s2) >= var_s1) {
                                var_s1 = (var_s1 * var_s2) + temp_a1;
                                if (*(u8 *)var_s0 == 0) {
                                    goto block_24;
                                }
                                goto loop_17;
                            }
                            return -1U;
                        }
                    }
                    var_s0 -= 1;
                    goto block_24;
                }
                goto block_24;
            }
block_24:
            if (arg1 != NULL) {
                *arg1 = var_s0;
            }
            var_v0 = var_s1;
            /* Duplicate return node #27. Try simplifying control flow for better match */
            return var_v0;
        }
        /* Duplicate return node #27. Try simplifying control flow for better match */
        return var_v0;
    }
    return var_v0;
}
