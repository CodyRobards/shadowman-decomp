/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */
s32 func_80221614(u8 *, s16, s16, s32, s32, s32, s32, s32); /* extern */

void func_802213DC(u8 *arg0, u8 *arg1, u16 arg2, s16 arg3, u8 arg4, u8 arg5, u8 arg6, u8 arg7) {
    u16 sp20;
    s16 var_s0;
    s16 var_s2;
    s16 var_v0;
    u16 var_s1;
    u8 temp_v0;
    u8 temp;

    var_s1 = arg2;
    sp20 = arg2;
    var_s2 = arg3;
    var_s0 = 0;
    if (*arg1 != 0) {
        do {
            temp_v0 = *(arg1 + (var_s0));
            var_s0 += 1;
            if (temp_v0 == 0xA) {
                var_s1 = sp20;
                var_s2 += *arg0 & 0x7F;
            } else {
                temp_v0 = (temp_v0 - 0x20);
                var_s1 += func_80221614(arg0, (s16) var_s1, var_s2, temp_v0, arg4 & 0xFF, arg5 & 0xFF, arg6 & 0xFF, arg7 & 0xFF);
            }
            
        } while (*(arg1 + var_s0) != 0);
    }
}
