void func_8026E26C(s32);
s32 func_8026E2F4(s32);
void func_80109318();
extern s32 D_2037C8[];
extern s32 D_80052770[];
typedef struct { s32 a, b, c, d; } Quad;
void func_80257DCC(void *arg0) {
    f32 temp_fv0;
    f32 temp_fv0f;
    f32 temp_fv0f_2;
    s32 temp_v1;
    s32 var_v0;
    u8 *temp_s0;
    u8 *temp_s1;
    f32 pos;
    Quad q;
    q = *(Quad *)D_2037C8;
    temp_s1 = *(u8 **)((u8 *)arg0 + 8);
    temp_s0 = *(u8 **)(temp_s1 + 0x6C);
    temp_v1 = *(s32 *)(temp_s0 + 0);
    switch (temp_v1) {
    case 0:
        if (func_8026E2F4(0x5E) != 0) {
            *(f32 *)(temp_s1 + 0x28) = *(f32 *)(temp_s1 + 0x28) + *(f32 *)0x2037D8;
            *(s32 *)(temp_s0 + 0) = 4;
            return;
        *(s32 *)(temp_s0 + 4) = *(s16 *)(temp_s1 + 0x7A);
        }
        *(f32 *)(temp_s0 + 8) = ((f32 *)&q)[*(s32 *)(temp_s0 + 4)];
        *(s16 *)(temp_s1 + 0x7A) = 0;
        pos = *(f32 *)(temp_s1 + 0x28);
        *(f32 *)(temp_s0 + 0x10) = pos;
        *(s32 *)(temp_s0 + 0) = 1;
        return;
    case 1:
        if (*(s16 *)(temp_s1 + 0x7A) == 1) {
            func_8026E26C(0x5E);
            *(f32 *)(temp_s0 + 0xC) = 0.0f;
            *(s32 *)(temp_s0 + 0) = 2;
        }
        return;
    case 2:
        temp_fv0 = *(f32 *)(temp_s0 + 8) - *(f32 *)0x2037DC;
        do { *(f32 *)(temp_s0 + 8) = temp_fv0; } while (0);
        if (temp_fv0 < 0.0f) {
            *(f32 *)(temp_s0 + 8) = 0.0f;
            func_80109318(0x1C6, temp_s1 + 0x24, 0, D_2037C8[3]);
            *(s32 *)(temp_s0 + 0) = 3;
            do { do { func_80109318(*(u16 *)(temp_s0 + 6) + 0x1C5, temp_s1 + 0x24, 0); } while (0); } while (0);
        }
        return;
    case 3:
        var_v0 = D_80052770[1];
        if (var_v0 != 0) {
            f32 c0 = *(f32 *)0x2037E0;
            f32 c1 = *(f32 *)0x2037E4;
            f32 c2 = *(f32 *)0x2037E8;
            do {
                temp_fv0f = (c0 - *(f32 *)(temp_s0 + 0xC)) * c1;
                if (*(f32 *)(temp_s0 + 8) < temp_fv0f) {
                    *(f32 *)(temp_s0 + 8) = *(f32 *)(temp_s0 + 8) + c2;
                } else {
                    *(f32 *)(temp_s0 + 8) = temp_fv0f;
                }
                *(f32 *)(temp_s0 + 0xC) = *(f32 *)(temp_s0 + 0xC) + *(f32 *)(temp_s0 + 8);
                var_v0--;
            } while (var_v0 != 0);
        }
        temp_fv0f_2 = *(f32 *)(temp_s0 + 0xC);
        if (*(f32 *)0x2037EC < temp_fv0f_2) {
            *(f32 *)(temp_s0 + 0xC) = *(f32 *)0x2037EC;
            func_80109318(0x1C7, temp_s1 + 0x24, 0, D_2037C8[3]);
            *(s32 *)(temp_s0 + 0) = 4;
        }
        *(f32 *)(temp_s1 + 0x28) = *(f32 *)(temp_s0 + 0xC);
        return;
    default:
        return;
    }
}
