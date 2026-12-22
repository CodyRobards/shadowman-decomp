f32 func_8025D960(f32 *v) {
    f32 t[3];
    f32 sq;
    f32 len;
    f32 a;

f32 func_8025D960(void *arg0) {
    f32 sp0[3];
    f32 temp_fv0;
f32 __repair_phase_temp_fv0;
    f32 temp_fv0_2;
    f32 temp_fv0_3;
    f32 temp_fv0f;
    f32 var_fv0;
    f32 var_fv0f;
    f32 temp;

    do { do { temp = *(f32 *)0x20A1B0; } while (0); } while (0);
    __repair_phase_temp_fv0 = M2C_FIELD(arg0, f32 *, 0);
    sp0[0] = __repair_phase_temp_fv0;
    temp_fv0_2 = M2C_FIELD(arg0, f32 *, 4);
    sp0[1] = temp_fv0_2;
    temp_fv0_3 = M2C_FIELD(arg0, f32 *, 8);
    temp_fv0f = (__repair_phase_temp_fv0 * __repair_phase_temp_fv0) + (temp_fv0_2 * temp_fv0_2) + (temp_fv0_3 * temp_fv0_3);
    temp_fv0 = temp;
    sp0[2] = temp_fv0_3;
    if (temp_fv0f != 0.0f) {
        temp_fv0 = temp_fv0f;
    }
    if (sqrtf(temp_fv0) != 0.0f) {
        var_fv0 = *(f32 *)0x20A1B4;
        if (temp_fv0f != 0.0f) {
            var_fv0 = temp_fv0f;
        }
        var_fv0f = sqrtf(var_fv0);
    } else {
        len = *(f32 *)0x20A1B8;
    }
    if (var_fv0f != 0.0f) {
        M2C_FIELD(arg0, f32 *, 0) = (f32) (sp0[0] / var_fv0f);
        M2C_FIELD(arg0, f32 *, 4) = (f32) (sp0[1] / var_fv0f);
        M2C_FIELD(arg0, f32 *, 8) = (f32) (sp0[2] / var_fv0f);
    } else {
        M2C_FIELD(arg0, f32 *, 8) = 0.0f;
        M2C_FIELD(arg0, f32 *, 4) = 0.0f;
        M2C_FIELD(arg0, f32 *, 0) = 0.0f;
    }
    return len;
}
