f32 func_80111FC8(f32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    f32 var_fv0f;
    f32 var_fv1;
    s32 var_a1;
    s32 var_v0;
    s32 var_v1;
    f32 temp;
    f32 temp2;
    var_a1 = arg1 >> 3;
    var_v1 = 0;
    if (var_a1 == 0) return arg0;
    temp = (f32) (arg2 << 0x10) + (f32) (arg3 & 0xFFFF);
    temp2 = temp * *(f32 *)0x1022E8;
    var_fv1 = *(f32 *)0x1022EC;
    var_fv0f = temp2;
    var_v0 = var_a1 & 1;
loop_3:
    var_a1 = var_a1 >> 1;
    if (var_v0 != 0) var_fv1 *= var_fv0f;
    do { var_v1 += 1; } while (0);
    if (var_a1 != 0) {
        var_v0 = var_a1 & 1;
        var_fv0f *= var_fv0f;
        if (var_v1 < 0x20) goto loop_3;
    }
    return arg0 * var_fv1;
}
