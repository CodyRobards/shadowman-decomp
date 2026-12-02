s32 func_80109318();
s32 func_80109A78();
f32 func_8023B800();
extern s32 D_80030C58;

void func_8024A750(void *arg0) {
    f32 temp_fv0;
    f32 var_fs0;
    s16 temp_v0;
    s32 temp_s2;
    s32 var_v0;
    s32 temp_v1;
    void *temp_s0_1;
    void *temp_s0_2;
    void *temp_s0_3;
    void *temp_s3;
    void *temp_s1;
    void *var_s0_1;
    void *var_s0_2;
    void *var_s2;

    temp_s3 = *(void **)((s8 *)arg0 + 8);
    temp_s1 = *(void **)((s8 *)temp_s3 + 0x6C);
    temp_v1 = *(s32 *)temp_s1;
    var_fs0 = 0.0f;
    var_s2 = NULL;
    switch (temp_v1) {
    case 0:
        var_s0_1 = *(void **)(*(s8 *)((s8 *)temp_s3 + 0x71) * 4 + D_80030C58);
        var_s0_2 = *(void **)var_s0_1;
        while (var_s0_2 != NULL) {
            if (*(s32 *)((s8 *)var_s0_2 + 0x18) == 2 && *(s16 *)((s8 *)var_s0_2 + 0x14) == 0x151) {
                var_s2 = *(void **)((s8 *)var_s0_2 + 8);
                temp_fv0 = func_8023B800((s8 *)temp_s3 + 0x24, (s8 *)var_s2 + 0x24);
                if (*(void **)((s8 *)temp_s1 + 0xC) == NULL || temp_fv0 < var_fs0) {
                    *(void **)((s8 *)temp_s1 + 0xC) = var_s2;
                    var_fs0 = temp_fv0;
                }
            }
            var_s0_2 = *(void **)var_s0_2;
        }
        if (var_s2 != NULL) {
            *(s32 *)temp_s1 = 1;
            *(void **)((s8 *)temp_s1 + 0xC) = var_s2;
            *(s32 *)((s8 *)temp_s1 + 4) = *(s16 *)((s8 *)temp_s3 + 0x7A);
            *(s16 *)((s8 *)temp_s3 + 0x7A) = 0;
        }
        return;
    case 1:
        temp_v0 = *(s16 *)((s8 *)temp_s3 + 0x7A);
        if (temp_v0 == temp_v1) {
            temp_s2 = *(s32 *)((s8 *)temp_s1 + 4);
            if (temp_s2 != temp_v0) {
                switch (temp_s2) {
                    case 0:
                        temp_s0_1 = (s8 *)temp_s3 + 0x24;
                        func_80109318(0xDB, temp_s0_1, 0);
                        *(s32 *)((s8 *)temp_s1 + 8) = func_80109318(0xE3, temp_s0_1, 1);
                        *(s32 *)temp_s1 = 2;
                        break;
                    case 2:
                        temp_s0_2 = (s8 *)temp_s3 + 0x24;
                        func_80109318(-1, temp_s0_2, 0);
                        *(s32 *)((s8 *)temp_s1 + 8) = func_80109318(-1, temp_s0_2, 1);
                        *(s32 *)temp_s1 = temp_s2;
                        break;
                }
            } else {
                temp_s0_3 = (s8 *)temp_s3 + 0x24;
                func_80109318(-1, temp_s0_3, 0);
                *(s32 *)((s8 *)temp_s1 + 8) = func_80109318(-1, temp_s0_3, 1);
                *(s32 *)temp_s1 = 2;
            }
        }
        return;
    case 2:
        if (**(s32 **)((s8 *)*(void **)((s8 *)temp_s1 + 0xC) + 0x6C) == 6) {
            func_80109A78(*(s32 *)((s8 *)temp_s1 + 8));
            *(s32 *)temp_s1 = 3;
        }
        return;
    }
}
