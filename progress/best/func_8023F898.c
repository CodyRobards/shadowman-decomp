typedef struct { float field_0; float field_4; float field_8; float field_C; } __repair_record_arg1;
void func_8023F898(void *arg0, void *arg1) {
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f11;
    f32 temp_f11_2;
    f32 temp_f11_3;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f3_3;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 temp_f6;
    f32 temp_f7;
    f32 temp_f7_2;
    f32 temp_f8;
    f32 temp_f8_2;
    f32 var_f7;

    temp_f7 = *(f32 *)((s8 *)arg0 + 0);
    temp_f11 = temp_f7 * temp_f7;
    temp_f6 = *(f32 *)((s8 *)arg0 + 4);
    temp_f4 = temp_f6 * temp_f6;
    temp_f3 = *(f32 *)((s8 *)arg0 + 8);
    temp_f2 = temp_f3 * temp_f3;
    temp_f0 = temp_f11 + temp_f4 + temp_f2;
    if (temp_f2 == temp_f0) {
        if (!(temp_f3 < 0.0f)) {
            ((__repair_record_arg1*)arg1)->field_4 = 0.0f;
            ((__repair_record_arg1*)arg1)->field_8 = 0.0f;
            ((__repair_record_arg1*)arg1)->field_C = 0.0f;
            ((__repair_record_arg1*)arg1)->field_0 = *(f32 *)0x2026B8;
            return;
        }
        ((__repair_record_arg1*)arg1)->field_0 = 0.0f;
        ((__repair_record_arg1*)arg1)->field_4 = 0.0f;
        ((__repair_record_arg1*)arg1)->field_C = 0.0f;
        ((__repair_record_arg1*)arg1)->field_8 = *(f32 *)0x2026BC;
        return;
    }
    if (temp_f4 == temp_f0) {
        temp_f8_2 = *(f32 *)0x2026C0;
        var_f7 = temp_f8_2;
        if (!(temp_f6 < 0.0f)) {
            var_f7 = -var_f7;
        }
        ((__repair_record_arg1*)arg1)->field_0 = temp_f8_2;
        ((__repair_record_arg1*)arg1)->field_4 = var_f7;
        ((__repair_record_arg1*)arg1)->field_8 = 0.0f;
        ((__repair_record_arg1*)arg1)->field_C = 0.0f;
    } else {
        temp_f0_2 = sqrtf(temp_f0);
        temp_f4_2 = temp_f0_2 + temp_f3;
        temp_f3_2 = temp_f7 * temp_f6;
        temp_f11_2 = temp_f11 + temp_f2;
        temp_f2_2 = (sqrtf(temp_f11_2) * temp_f4_2) + (temp_f3 * temp_f0_2) + temp_f11_2;
        temp_f3_3 = temp_f3_2 * temp_f4_2;
        temp_f8 = temp_f4_2 * temp_f2_2;
        temp_f7_2 = (-temp_f6 * temp_f2_2) + (temp_f3_2 * temp_f7);
        temp_f2_3 = (temp_f7 * temp_f2_2) + (temp_f3_2 * temp_f6);
        temp_f11_3 = *(f32 *)0x2026C4 / (f32) sqrt((f64) ((temp_f8 * temp_f8) + (temp_f7_2 * temp_f7_2) + (temp_f2_3 * temp_f2_3) + (temp_f3_3 * temp_f3_3)));
        ((__repair_record_arg1*)arg1)->field_0 = (f32) (temp_f8 * temp_f11_3);
        ((__repair_record_arg1*)arg1)->field_4 = (f32) (temp_f7_2 * temp_f11_3);
        ((__repair_record_arg1*)arg1)->field_8 = (f32) (temp_f2_3 * temp_f11_3);
        ((__repair_record_arg1*)arg1)->field_C = (f32) (temp_f3_3 * temp_f11_3);
    }
}
