typedef s32 M2C_UNK;
typedef struct { float field_0; float field_4; } __repair_record_var_v1;
M2C_UNK func_80237B58();
extern f32 D_80069758;
extern f32 D_8006988C;
extern f32 D_80069898;
extern s32 D_8006989C;
extern s32 D_80072BFC;
extern s32 D_8007B0F8;
extern s32 D_8002DBF0;
extern s32 D_80031C50;
extern s32 D_80069878;
extern s32 D_80069880;
extern s32 D_80069890;
void func_802387D8(void *arg0, f32 *arg2, void *arg3) {
  s8 *__repair_entry_var_t0;
  s32 sentinel_neg0 = -1;
    f32 __repair_pin_0;
    f32 sp14;
    f32 *outp = &sp14;
    f32 *var_a1;
    f32 *var_a2;
    f32 *var_v1;
    f32 temp_ft2;
    f32 temp_fv0;
    f32 temp_fv0f;
    f32 temp_fv0f_2;
    f32 temp_fv0f_3;
    f32 temp_fv0f_4;
    f32 var_ft0;
    f32 var_ft0f;
    f32 var_ft1;
    s32 var_a0;
    s32 var_a0_2;
    s32 var_t1;
    f32 *stackOut;
    s32 var_v1_2;
    s8 *var_t0;
    void *temp_v0;
    void *var_a3;
    var_a3 = arg3;
    var_a2 = arg2;
    temp_v0 = *(void **)((s8 *)arg0 + 0x64);
    var_t0 = *(s8 **)((s8 *)temp_v0 + 0x28);
    var_t1 = *(u16 *)((s8 *)temp_v0 + 0x3A) - 1;
    if (var_t1 != sentinel_neg0) {
        var_a3 = var_t0 + 4;
        temp_ft2 = *(f32 *)0x202478;
        loop_0: {
            var_ft1 = D_8006988C;
            temp_fv0f = (f32) *var_t0 * *(f32 *)((s8 *)&D_80069880 + 0);
            var_ft0 = *(f32 *)((s8 *)&D_80069878 + 0);
            var_ft0f = *(f32 *)((s8 *)&D_80069878 + 4);
            temp_fv0f_2 = temp_fv0f + ((f32) *((s8 *)var_a3 - 3) * *(f32 *)((s8 *)&D_80069880 + 4));
            sp14 = temp_fv0f_2;
            {
                f32 ph = (temp_fv0f_2 + ((f32) *((s8 *)var_a3 - 2) * *(f32 *)((s8 *)&D_80069880 + 8))) * temp_ft2;
                if (ph > (__repair_pin_0 = 0.0f)) {
                    var_ft1 += ph * D_80069898;
                    var_ft0f += ph * *(f32 *)((s8 *)&D_80069890 + 4);
                    var_ft0 += ph * *(f32 *)((s8 *)&D_80069890 + 0);
                }
            }
            var_a0 = D_8006989C - 1;
            var_a1 = &D_80069758;
            if (var_a0 != sentinel_neg0) {
                __repair_entry_var_t0 = var_t0;
                var_a2 = &sp14;
                var_v1 = &D_80069758 + 0x14;
                loop_1: {
                    temp_fv0f_3 = (f32) *__repair_entry_var_t0 * *var_a1;
                    *var_a2 = temp_fv0f_3;
                    temp_fv0f_4 = temp_fv0f_3 + ((f32) *((s8 *)var_a3 - 3) * *(f32 *)((s8 *)var_v1 - 0x10));
                    *var_a2 = temp_fv0f_4;
                    *var_a2 = (temp_fv0f_4 + ((f32) *((s8 *)var_a3 - 2) * *(f32 *)((s8 *)var_v1 - 0xC))) * temp_ft2;
                    if (sp14 > (__repair_pin_0 = 0.0f)) {
                        temp_fv0 = sp14 * ((__repair_record_var_v1 *)var_v1)->field_4;
                        var_ft1 += temp_fv0 * *(f32 *)((s8 *)var_v1 - 8);
                        var_ft0f += temp_fv0 * *(f32 *)((s8 *)var_v1 - 4);
                        sp14 = temp_fv0;
                        var_ft0 += temp_fv0 * ((__repair_record_var_v1 *)var_v1)->field_0;
                    }
                    var_v1 += 7;
                    var_a0 -= 1;
                    var_a1 += 7;
                } if (var_a0 != sentinel_neg0) { goto loop_1; }
            }
            var_a0 = (s32) var_ft0;
            if (var_a0 >= 0x100) var_a0 = 0xFF;
            var_v1_2 = (s32) var_ft0f;
            if (var_v1_2 >= 0x100) var_v1_2 = 0xFF;
            var_a0_2 = (s32) var_ft1;
            if (var_a0_2 >= 0x100) var_a0_2 = 0xFF;
            *(s32 *)var_a3 = (s32) ((var_a0_2 <<= 0x18) | ((var_v1_2 & 0xFF) << 0x10) | ((var_a0 & 0xFF) << 8) | 0xFF);
            var_a3 = (s8 *)var_a3 + 8;
            var_t1 -= 1;
            var_t0 += 8;
        } if (var_t1 != sentinel_neg0) { goto loop_0; }
    }
    if (D_80072BFC != 0) {
        func_80237B58(arg0, &D_8002DBF0, var_a2, var_a3);
    }
    if (D_8007B0F8 != 0) {
        func_80237B58(arg0, &D_80031C50);
    }
}
