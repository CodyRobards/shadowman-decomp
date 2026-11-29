s32 func_80109318(s32, void *, s32);
s32 func_8025A390(s32);
s32 func_802601F4(s32);
s32 func_8026E26C(s32);
s32 func_8026E2F4(s32);
extern s32 D_25A550;
extern s32 D_8002DBD0;
extern s32 D_80072C50;
extern u8 D_80072D0C;
extern s32 D_80074BB0;
extern s16 D_80075F60;
extern s16 D_80075F62;

void func_8025A3D8(void *arg0) {
    void *temp_s0;
    s32 *temp_s1;
    s32 *var_a0;
    s32 *var_a0_1;
    s32 var_a1;
    s32 *p;

    temp_s0 = *(void **)((u8 *)arg0 + 8);
    temp_s1 = *(s32 **)((u8 *)temp_s0 + 0x6C);
    if (*temp_s1 == 0) {
        *(s16 *)((u8 *)temp_s0 + 0x7A) = 0;
        var_a0_1 = (void *)(&D_80072C50); var_a0 = (void *)((char *)var_a0_1 + (s32)(4));
        *(u16 *)((u8 *)temp_s0 + 0x78) = *(u16 *)((u8 *)temp_s0 + 0x78) | 1;
        var_a1 = 4;
        *temp_s1 = 1;
        __repair_rows: {
            *var_a0 = 0;
            var_a1 -= 1;
            var_a0 -= 1;
        }
if (var_a1 >= 0) goto __repair_rows;
        if (func_8026E2F4(func_8025A390(D_80074BB0)) != 0) {
            *(u16 *)((u8 *)temp_s0 + 0x7E) = *(u16 *)((u8 *)temp_s0 + 0x7E) & 0xFBFF;
            *temp_s1 = 2;
        }
    } else if (*temp_s1 == 1) {
        p = &D_8002DBD0;
        if (*(s16 *)((u8 *)temp_s0 + 0x7A) == 1) {
            if (D_80072D0C != 0) {
                *(u16 *)((u8 *)temp_s0 + 0x7E) = *(u16 *)((u8 *)temp_s0 + 0x7E) & 0xFBFF;
                *temp_s1 = 2;
                *(s16 *)((u8 *)temp_s0 + 0x7A) = 0;
                if (p[1] == 0x14) {
                    func_802601F4(0x14);
                    D_80075F60 = -1;
                } else if (p[5] == 0x14) {
                    func_802601F4(0x14);
                    D_80075F62 = -1;
                }
                func_8026E26C(func_8025A390(D_80074BB0));
                func_80109318(0xEA, (u8 *)temp_s0 + 0x24, 0);
            }
        }
    }
    *(s32 **)((u8 *)arg0 + 0x10) = &D_25A550;
}
