/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */
s32 func_8011E150();                             /* extern */

s32 func_8011E3A8(f32 arg0) {
    s32 temp_ret;

    if (!(arg0 < 0.0f)) {
        return func_8011E150();
    }
    temp_ret = func_8011E150(-arg0);
    return -temp_ret - (-(s32) (u32) (u64) temp_ret != 0);
}
