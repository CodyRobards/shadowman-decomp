extern void func_8011BA20(f32 *, s32, s32);
extern f32 func_8022EBE8(f32);
extern f32 func_8022EC3C(f32);
extern void *func_8023E724(void *, s32, f32 *, s32 *);
extern void func_80299D50(s32, s32 *, f32 *, f32, f32, s32);
extern void func_802BA2B0(s32, s32, s32);
extern u32 D_8007DB88[];

void func_802B9940(void *arg0, void *arg1) {
    f32 sp18[3];
    char sp28[0x10];
    f32 sp38[3];
    s32 var_a0;
    f32 *var_v0;
    f32 *var_v0_entry;
    f32 temp_fs0f;
    f32 temp_fs1;
    f32 temp_fs1f;
    f32 temp_fv0f;
    f32 temp_fv1;
    f32 var_fs0;
    f32 var_fv0;
    s16 temp_v1;
    s32 var_s0;
    s32 var_s1;
    u32 temp_v0;
    void *temp_s3;
    void *temp_s5;

    if (*(u8 *)((u8 *)arg0 + 0x16) == 1) {
        func_8011BA20(sp18, 0, 0xC);
        func_8011BA20(sp38, 0, 0xC);
        temp_s5 = *(void **)((u8 *)arg0 + 0x24);
        temp_fv1 = *(f32 *)temp_s5;
        temp_s3 = *(void **)((u8 *)arg1 + 0x10C);
        if (temp_fv1 > 0.0f) {
            var_v0_entry = (f32 *)&D_8007DB88[1];
            /*__repair_loop_weight*/do {do {do { var_s0 = 0; } while (0);} while (0);} while (0);
            if (temp_s3 != NULL) {
                temp_v1 = *(s16 *)((u8 *)temp_s3 + 0x3E);
                temp_fv0f = (f32)temp_v1;
                var_s1 = (s32)(temp_fv0f - ((temp_fv1 * temp_fv0f) / *(f32 *)((u8 *)temp_s5 + 4)));
                if (var_s1 < 0) {
                    var_s1 = 0;
                }
                if (temp_v1 < var_s1) {
                    var_s1 = temp_v1;
                }
                
                if (var_s1 > 0) {
                    temp_fs0f = *(f32 *)0x217E9C;
                    temp_fs1f = *(f32 *)0x217EA0;
                    temp_fs1 = *(f32 *)0x217EA4;
                    do {
                        sp38[0] = func_8022EBE8(temp_fs0f);
                        sp38[1] = func_8022EC3C(temp_fs0f);
                        sp38[2] = func_8022EBE8(temp_fs0f);
                        func_8023E724(temp_s3, var_s0, sp18, sp28);
                        temp_v0 = *(u32 *)((u8 *)arg0 + 0x10);
                        if (temp_v0 == 1) {
                            var_fs0 = func_8022EC3C(*(f32 *)0x217EA8) + temp_fs1f;
                            var_fv0 = func_8022EC3C(*(f32 *)0x217EAC);
                            var_a0 = 0x4B;
                            func_80299D50(var_a0, sp28, sp38, var_fs0, var_fv0 + temp_fs1, 1);
                        } else if ((temp_v0 != 0) && ((temp_v1 = temp_v0 < 4U) != 0)) {
                            var_fs0 = func_8022EC3C(*(f32 *)0x217EB0) + temp_fs1f;
                            var_fv0 = func_8022EC3C(*(f32 *)0x217EB4);
                            var_a0 = 3;
                            func_80299D50(var_a0, sp28, sp38, var_fs0, var_fv0 + temp_fs1, 1);
                        }
                        var_s0 += 1;
                    } while (var_s0 < var_s1);
                }
                var_v0 = (f32 *)&D_8007DB88[1];
            }
            *(f32 *)temp_s5 = *(f32 *)temp_s5 - *var_v0;
        }
    } else {
        func_802BA2B0(4, *(s32 *)arg0, *(s32 *)((u8 *)arg0 + 8));
    }
}
