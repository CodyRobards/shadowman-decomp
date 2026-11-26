/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */
u8 *func_80106930();
s32 func_8011BF70();
s32 func_80226F54();
s32 func_802D5C90();
extern char D_21B19C[];

void func_802D5B7C(s32 arg0, s16 arg1) {
    s32 sp10;
    s32 var_s2;
    s32 var_v1;
    u8 *temp_v0;
    char *var_s0;
    u8 var_a0;

    temp_v0 = func_80106930(arg0, arg1);
    var_s0 = temp_v0;
    if (temp_v0 != NULL) {
        var_s2 = 0;
        do {
            var_s0 += 1;
            if (*(u8 *)var_s0 != 0x3C) {
                do {
                    var_s0 += 1;
                } while (*(u8 *)var_s0 != 0x3C);
            }
            var_a0 = *(u8 *)var_s0;
            var_v1 = 0;
            if (var_a0 != 0x3E) {
loop_7:
                if (var_v1 < 0x50) {
                    var_s0 += 1;
                    *(&sp10 + var_v1) = var_a0;
                    var_a0 = *(u8 *)var_s0;
                    var_v1 += 1;
                    if (var_a0 != 0x3E) {
                        goto loop_7;
                    }
                }
            }
            *(&sp10 + var_v1) = 0;
            if (func_8011BF70(&sp10, D_21B19C) == 0) {
                var_s2 = 1;
            } else {
                var_s0 += 1;
                if (*(u8 *)var_s0 != 0xA) {
                    do {
                        var_s0 += 1;
                    } while (*(u8 *)var_s0 != 0xA);
                }
loop_14:
                if (func_80226F54(*(u8 *)var_s0) != 0) {
                    var_s0 += 1;
                    goto loop_14;
                }
                func_802D5C90(&sp10, var_s0);
            }
        } while (var_s2 == 0);
    }
}
