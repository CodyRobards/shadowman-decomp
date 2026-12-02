s32 func_8026E2F4(s32);
void func_8023B630(f32 *,f32 *,f32 *);
void func_80109318(s32, void *, s32);
typedef struct { s32 field_0; unsigned char pad_4[8]; f32 field_C; } S;
extern s32 D_80052774;
void func_80258ABC(void *arg0) {
    void *temp_s0, *temp_s1;
    s32 temp_v1, var_s2;
    f32 temp_fs0, temp_fs1, temp_fs2, temp_fs0f, temp_fs1f, temp_fv0, temp_fv0f, temp_fv0f_2, temp_fv0_2;
    temp_s0 = *(void **)((u8 *)arg0 + 8);
    temp_s1 = *(void **)((u8 *)temp_s0 + 0x6C);
    temp_v1 = ((S *)temp_s1)->field_0;
    switch (temp_v1) {
    case 0:
        *(s16 *)((u8 *)temp_s0 + 0x7A) = 0;
        ((S *)temp_s1)->field_0 = 1;
        if (func_8026E2F4(0x9A) != 0) {
            *(f32 *)((u8 *)temp_s0 + 0x18) = *(f32 *)0x203838;
            ((S *)temp_s1)->field_0 = 4;
            func_8023B630((f32 *)((u8 *)temp_s0 + 0x18), (f32 *)((u8 *)temp_s0 + 0x34), (f32 *)((u8 *)temp_s0 + 0x24));
        }
        return;
    case 1:
        if (*(s16 *)((u8 *)temp_s0 + 0x7A) == temp_v1) {
            func_80109318(0x1CF, (u8 *)temp_s0 + 0x24, 0);
            ((S *)temp_s1)->field_0 = 2;
            ((S *)temp_s1)->field_C = *(f32 *)0x20383C;
            return;
        }
        break;
    default:
        var_s2 = D_80052774;
        if (var_s2 != 0) {
            temp_fs2 = *(f32 *)0x203840; temp_fs0 = *(f32 *)0x203844; temp_fs1f = *(f32 *)0x203848;
            temp_fs1 = *(f32 *)0x20384C; temp_fs0f = *(f32 *)0x203850;
            do {
                temp_fv0f = ((S *)temp_s1)->field_C + (*(f32 *)((u8 *)temp_s0 + 0x18) * temp_fs2);
                ((S *)temp_s1)->field_C = temp_fv0f;
                temp_fv0 = *(f32 *)((u8 *)temp_s0 + 0x18);
                temp_fv0f_2 = temp_fv0 + temp_fv0f;
                *(f32 *)((u8 *)temp_s0 + 0x18) = temp_fv0f_2;
                if ((temp_fs0 < temp_fv0) && (temp_fv0f_2 <= temp_fs0)) {
                    if (((S *)temp_s1)->field_0 == 2) {
                        func_80109318(0x1D0, (u8 *)temp_s0 + 0x24, 0);
                        ((S *)temp_s1)->field_0 = 3;
                    }
                    *(f32 *)((u8 *)temp_s0 + 0x18) = (-*(f32 *)((u8 *)temp_s0 + 0x18) - temp_fs1f) + temp_fs0;
                    temp_fv0_2 = -(((S *)temp_s1)->field_C * temp_fs1);
                    ((S *)temp_s1)->field_C = temp_fv0_2;
                    if (temp_fv0_2 < temp_fs0f) {
                        ((S *)temp_s1)->field_0 = 4;
                        *(f32 *)((u8 *)temp_s0 + 0x18) = temp_fs0;
                    }
                }
                var_s2 -= 1;
            } while (var_s2 != 0);
        }
        func_8023B630((f32 *)((u8 *)temp_s0 + 0x18), (f32 *)((u8 *)temp_s0 + 0x34), (f32 *)((u8 *)temp_s0 + 0x24));
        break;
    }
}
