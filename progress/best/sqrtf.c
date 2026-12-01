extern f32 D_102930[8];
extern f32 D_102950[16];

f32 sqrtf(f32 arg0, f32 arg1) {
    f32 temp_fv1f;
    f32 var_fa0;
    f32 var_fa0_2;
    f32 var_fa1;
    f32 var_fv0;
    f32 var_fv1f;
    s32 var_a0;
    var_fa0 = arg0;
    var_fa1 = arg1;
    var_a0 = 0;
    if (var_fa0 < 0.0f) { var_a0 = 0xF; var_fa0 = -var_fa0; }
    if (var_fa1 < 0.0f) { var_a0 ^= 7; var_fa1 = -var_fa1; }
    var_fv1f = var_fa1;
    if (var_fa1 < var_fa0) { var_a0 ^= 3; }
    else { var_fv1f = var_fa0; var_fa0 = var_fa1; }
    var_fv0 = 0.0f;
    if (var_fa0 != 0.0f) {
        if (var_fv1f < (var_fa0 * *(f32 *)0x102990)) { var_fa0_2 = var_fv1f / var_fa0; goto sqrt_tail; }
        var_a0 ^= 1;
        var_fa0_2 = (var_fa0 - var_fv1f) / (var_fv1f + var_fa0);
sqrt_tail:
        if (var_a0 & 1) var_fa0_2 = -var_fa0_2;
        temp_fv1f = var_fa0_2 * var_fa0_2;
        var_fa1 = D_102930[7] + (temp_fv1f * (D_102930[6] + (temp_fv1f * (D_102930[5] + (temp_fv1f * (D_102930[4] + (temp_fv1f * (D_102930[3] + (temp_fv1f * (D_102930[2] + (temp_fv1f * D_102930[1])))))))))));
        var_fv0 = D_102950[var_a0] + (var_fa0_2 * var_fa1);
    }
    return var_fv0;
}
