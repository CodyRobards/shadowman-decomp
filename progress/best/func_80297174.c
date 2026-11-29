static __inline__ int __repair_inline(s32 a, s32 b) { return a > b; }

extern s32 D_8007DB88;

void func_80297174(void *arg0, f32 arg1) {
    f32 temp_ft0;
    f32 temp_fv0;
    f32 temp_fv0f;
    f32 temp_fv1;
    f32 var_fv1f;
    s32 temp_a0;
    s32 var_a1;
    f32 a18;
    f32 a20;
    f32 a1c;

    var_fv1f = arg1;
    temp_fv0f = *(f32 *)((s8 *)&D_8007DB88 + 4) * *(f32 *)0x2158F8;
    temp_a0 = (s32) temp_fv0f;
    temp_a0 = temp_a0 / 10;
    var_a1 = 1; if (__repair_inline(temp_a0, 1)) {
        do {
            var_fv1f *= arg1;
            var_a1 += 1;
        } while (var_a1 < temp_a0);
    }
    a1c = *(f32 *)((s8 *)arg0 + 0x1C);
    a20 = *(f32 *)((s8 *)arg0 + 0x20);
    a18 = *(f32 *)((s8 *)arg0 + 0x18);
    temp_fv1 = a1c * var_fv1f;
    temp_fv0 = (*(f32 *)0x215900 - arg1) * ((f32) (s32) temp_fv0f * *(f32 *)0x2158FC);
    temp_ft0 = a20 * var_fv1f;
    *(f32 *)((s8 *)arg0 + 0x20) = temp_ft0;
    do { *(f32 *)((s8 *)arg0 + 0x18) = a18 * var_fv1f;
    *(f32 *)((s8 *)arg0 + 0x1C) = temp_fv1;
    *(f32 *)((s8 *)arg0 + 0x20) = temp_ft0 - temp_ft0 * temp_fv0;
    *(f32 *)((s8 *)arg0 + 0x18) = temp_fv1 - temp_fv1 * temp_fv0; } while (0);
}
