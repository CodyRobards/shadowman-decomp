/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */
s32 func_8023646C();                             /* extern */

s32 func_80233D40(s32 arg0) {
    s32 saved_reg_s1;
    s32 temp_s1;
    s32 temp_s1_2;

    temp_s1_2 = ((saved_reg_s1 | 0xFF) & 0xFFFFFF) | (func_8023646C() << 0x18);
    temp_s1 = (temp_s1_2 & 0xFF00FFFF) | ((func_8023646C(arg0) & 0xFF) << 0x10);
    return (temp_s1 & 0xFFFF00FF) | ((func_8023646C(arg0) & 0xFF) << 8);
}
