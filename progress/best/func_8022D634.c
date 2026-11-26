/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */
extern s32 D_80000300;

s32 func_8022D634(s32 arg0, s32 arg1) {
    s32 var_a3;
    s32 var_v1;

    var_a3 = 0xF0;
    if (D_80000300 == 0) {
        var_a3 = 0x100;
    }
    var_v1 = arg0 >= 0x141;
    if (var_a3 < arg1) {
        var_v1 += 2;
    }
    if (D_80000300 != 1) {
        if (D_80000300 < 2) {
            if (D_80000300 != 0) {
                return var_v1;
            }
            var_v1 += 4;
            goto block_12;
        }
        if (D_80000300 != 2) {
            return var_v1;
        }
        var_v1 += 8;
        goto block_12;
    }
block_12:
    return var_v1;
}
