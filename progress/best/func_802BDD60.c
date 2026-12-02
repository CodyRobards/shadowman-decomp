s32 func_80109318();
s32 func_8026E26C();
s32 func_8026E2F4();
s32 func_8029FD28();
extern u32 D_80030BCC;
extern char D_80045440[];
extern s32 D_800458F0;
extern s32 D_80074BB0[3];
extern char D_80075568[];
extern char D_80075F20[];
void func_802BDD60(void) {
    s32 *var_v0;
    s32 *var_s3;
    s32 *var_s4;
    f32 temp_ft0;
    f32 temp_fv1;
    f32 var_fv1f;
    s32 var_s1;
    u32 var_s2;
    void *var_s0;
    if (D_800458F0 != 0) return;
    var_s1 = D_80074BB0[0];
    if (var_s1 != 0x11) {
        if (var_s1 < 0x12) {
            var_s2 = 0;
            if (var_s1 != 0x10) {
                var_v0 = (s32 *)0x80070000;
            } else {
                var_s1 = 0;
                goto block_12;
            }
        } else if (var_s1 != 0x12) {
            var_s2 = 0;
            if (var_s1 != 0x13) {
                var_v0 = (s32 *)0x80070000;
            } else {
                var_s1 = 3;
                goto block_12;
            }
        } else {
            var_s1 = 2;
            goto block_12;
        }
    } else {
        var_s1 = 1;
block_12:
        var_s2 = 0;
        var_s3 = (s32 *)D_80075568;
        var_v0 = var_s3;
        var_s4 = (s32 *)D_80075F20;
    }
    var_s0 = (u8 *)D_80045440 + 4;
    do {
        if (*(s32 *)((u8 *)var_s0 + 0xC) == var_s1) {
            var_fv1f = *(f32 *)((u8 *)var_v0 + 0x28) - *(f32 *)((u8 *)var_s0 + 4);
            temp_ft0 = *(f32 *)((u8 *)var_v0 + 0x24) - *(f32 *)((u8 *)var_s0 + 0);
            temp_fv1 = *(f32 *)((u8 *)var_v0 + 0x2C) - *(f32 *)((u8 *)var_s0 + 8);
            if (var_s1 == 0xB) var_fv1f *= 2.0f;
            if (var_s1 == 2) var_fv1f *= *(f32 *)0x218164;
            if (((temp_ft0 * temp_ft0) + (var_fv1f * var_fv1f) + (temp_fv1 * temp_fv1)) < *(f32 *)((u8 *)var_s0 + 0x14)) {
                if (func_8026E2F4(*(s32 *)((u8 *)var_s0 + 0x10)) == 0) {
                    func_8026E26C(*(s32 *)((u8 *)var_s0 + 0x10));
                    func_8029FD28();
                    func_80109318(0xF1, (s8 *)var_v0 + 0x24, 0);
                    *((u8 *)var_s4 + 1) = *((u8 *)var_s0 + 0x1F);
                }
                D_80030BCC = var_s2;
            }
        }
        var_s2 += 1;
        var_s0 = (u8 *)var_s0 + 0x20;
    } while (var_s2 < 0xF);
}
