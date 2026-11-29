f32 func_8011B7E0(f32, f32);

void func_80236A18(void *arg0, void *arg1, void *arg2) {
    f32 temp_fs0;
    f32 temp_fs0f;
    f32 temp_fs1;
    f32 temp_fs1f;
    f32 var_fv0f;
    f32 var_fv0f_2;

    *(s32 *)((s8 *)arg2 + 8) = 0;
    temp_fs0f = *(f32 *)((s8 *)arg1 + 8) - *(f32 *)((s8 *)arg0 + 8);
    temp_fs0 = *(f32 *)((s8 *)arg1 + 0) - *(f32 *)((s8 *)arg0 + 0);
    temp_fs1 = *(f32 *)((s8 *)arg1 + 4) - *(f32 *)((s8 *)arg0 + 4);
    var_fv0f = -((func_8011B7E0(temp_fs0f, temp_fs0) - *(f32 *)0x2023E4) * *(f32 *)0x2023E8);
    if (var_fv0f < 0.0f) {
        var_fv0f += *(f32 *)0x2023EC;
    }
    *(f32 *)((s8 *)arg2 + 4) = var_fv0f;
    temp_fs1f = *(f32 *)0x2023E8;
    var_fv0f_2 = -(func_8011B7E0(temp_fs1, (temp_fs0 * temp_fs0) + (temp_fs0f * temp_fs0f)) * temp_fs1f);
    if (var_fv0f_2 < 0.0f) {
        var_fv0f_2 += *(f32 *)0x2023F0;
    }
    *(f32 *)((s8 *)arg2 + 0) = var_fv0f_2;
}
