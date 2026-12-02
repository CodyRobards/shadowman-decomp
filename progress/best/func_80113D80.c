/* machine draft (m2c) for sn-n64-281 -G8 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64 -fno-expensive-optimizations, tried by autopilot */
extern s32 D_800285C0;

s32 func_80113D80(s32 arg0) {
    f32 temp_f0;
    f64 var_f4;
    s32 var_a3;
    s32 var_v0;
    u32 var_a2;
    f32 temp;
    f64 temp2;
    f32 temp3;
    f32 temp4;

    temp2 = (f64) arg0;
    var_f4 = temp2;
    if (arg0 < 0) {
        var_f4 += *(f64 *)0x102500;
    }
    do { temp3 = (f32) var_f4; } while (0);
    temp4 = *(f32 *)0x102508;
    temp = (f32) D_800285C0;
    temp_f0 = (temp / temp3) + temp4;
    temp = *(f32 *)0x10250C;
    if (temp > temp_f0) {
        var_a2 = (u32) (s32) temp_f0;
        var_v0 = var_a2 < 0x84U;
    } else {
        var_a2 = (s32) (temp_f0 - temp) | 0x80000000;
        var_v0 = var_a2 < 0x84U;
    }
    if (var_v0 != 0) {
        return -1;
    }
    var_a3 = var_a2 / 66;
    if ((u32) (var_a3 & 0xFF) >= 0x11U) {
        var_a3 = 0x10;
    }
    *(volatile s32 *)0xA4500010 = var_a2 - 1;
    *(volatile s32 *)0xA4500014 = (var_a3 & 0xFF) - 1;
    *(volatile s32 *)0xA4500008 = 1;
    return (s32) D_800285C0 / (s32) var_a2;
}
