/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */
void func_801133B0(f32 *arg0, s32 arg1, f32 *arg2) {
    u8 sp[256];
    f32 *temp_v0;
    f32 *temp_v0_2;
    char *var_a0;
    char *var_a0_2;
    char *var_a2;
    char *var_a3;
    f32 temp_fv0f;
    s32 var_t0;
    s32 var_t1;
    s32 var_t1_2;
    s32 var_t3;
    s32 var_t3_2;
    s32 var_t4;
    s32 var_t5;
    s32 var_v1;
    s32 var_v1_2;

    var_a0 = arg0;
    var_a2 = arg2;
    var_t3 = 0;
    do {
        var_t1 = 0;
        var_t5 = var_t3 * 0x10;
        var_t4 = 0;
loop_2:
        temp_v0 = sp + var_t5;
        *temp_v0 = 0.0f;
        var_t0 = 0;
        var_a3 = var_a0;
        var_v1 = arg1;
loop_3:
        temp_fv0f = *(f32 *)var_a3 * *(s32 *)(var_t4 + var_v1);
        var_a3 += 4;
        var_v1 += 0x10;
        var_t0 += 1;
        *temp_v0 += temp_fv0f;
        if (var_t0 < 4) {
            goto loop_3;
        }
        var_t5 += 4;
        var_t1 += 1;
        var_t4 += 4;
        if (var_t1 < 4) {
            goto loop_2;
        }
        var_t3 += 1;
        var_a0 += 0x10;
    } while (var_t3 < 4);
    var_t3_2 = 0;
    do {
        var_t1_2 = 0;
        var_a0_2 = var_a2;
        var_v1_2 = var_t3_2 * 0x10;
loop_8:
        temp_v0_2 = sp + var_v1_2;
        var_v1_2 += 4;
        var_t1_2 += 1;
        *(f32 *)var_a0_2 = *temp_v0_2;
        var_a0_2 += 4;
        if (var_t1_2 < 4) {
            goto loop_8;
        }
        var_t3_2 += 1;
        var_a2 += 0x10;
    } while (var_t3_2 < 4);
}
