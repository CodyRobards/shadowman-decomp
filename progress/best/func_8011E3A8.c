/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */
s32 func_8011E150();                             /* extern */

s32 func_8011E3A8(f32 arg0) {
    f32 __repair_pin_0 = 0.0f;
    s32 temp_ret;
    s32 temp;

    do { do { if (!(arg0 < (__repair_pin_0 = 0.0f))) {
        return func_8011E150();
    } } while (0); } while (0);
    do { temp_ret = func_8011E150(-arg0);
    temp = -(s32) (u32) (u64) temp_ret; } while (0);
    return -temp_ret - (temp != 0);
}
