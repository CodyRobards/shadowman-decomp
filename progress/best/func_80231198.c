typedef struct { f32 x, y, z; } F32x3;
void func_80231198(void *arg0, f32 arg1, void *arg2) {
    f32 sp0[3];
    f32 sp10[3];
    f32 sp20[3];
    f32 sp30[3];
    s32 sp40[3];
    s32 sp50[3];
    f32 temp_fv0f;
    f32 temp_fv1;
    u16 **var_a0;
    u16 *var_a3;
    u32 temp_v0;
    u32 var_a1;
    s32 temp;
    s32 temp2;

    var_a0 = (*(u16 ***)((s8 *)arg0 + 4));
    temp_v0 = (*(u16 *)((s8 *)arg0 + 0)) - 1;
    var_a3 = *var_a0;
    var_a1 = 0;
    if (temp_v0 != 0) {
        do {
            if (!(arg1 < (f32) **var_a0)) {
                var_a3 = *var_a0;
                var_a1 += 1;
                var_a0 += 1;
                if (var_a1 < temp_v0) continue;
            }
            break;
        } while (1);
    }
    temp = *(s32 *)((s8 *)var_a3 + 8);
    temp2 = *(s32 *)((s8 *)var_a3 + 0xC);
    sp40[0] = (*(s32 *)((s8 *)var_a3 + 4));
    sp40[1] = temp;
    sp40[2] = temp2;
    sp50[0] = (*(s32 *)((s8 *)var_a3 + 0x44));
    sp50[2] = (*(s32 *)((s8 *)var_a3 + 0x4C));
    sp50[1] = (*(s32 *)((s8 *)var_a3 + 0x48));
    *(F32x3 *)&sp0[0] = *(F32x3 *)((char *)(var_a3) + 0x10);
    *(F32x3 *)&sp10[0] = *(F32x3 *)((char *)(var_a3) + 0x1C);
    temp_fv0f = (f32) (*(u16 *)((s8 *)var_a3 + 0));
    *(F32x3 *)&sp20[0] = *(F32x3 *)((char *)(var_a3) + 0x28);
    temp_fv1 = (arg1 - temp_fv0f) / ((f32) (*(u16 *)((s8 *)var_a3 + 0x40)) - temp_fv0f);
    *(F32x3 *)&sp30[0] = *(F32x3 *)((char *)(var_a3) + 0x34);
    (*(f32 *)((s8 *)arg2 + 0)) = (f32) (sp30[0] + (sp20[0] * temp_fv1) + (sp10[0] * temp_fv1 * temp_fv1) + (sp0[0] * temp_fv1 * temp_fv1 * temp_fv1));
    (*(f32 *)((s8 *)arg2 + 4)) = (f32) (sp30[1] + (sp20[1] * temp_fv1) + (sp10[1] * temp_fv1 * temp_fv1) + (sp0[1] * temp_fv1 * temp_fv1 * temp_fv1));
    (*(f32 *)((s8 *)arg2 + 8)) = (f32) (sp30[2] + (sp20[2] * temp_fv1) + (sp10[2] * temp_fv1 * temp_fv1) + (sp0[2] * temp_fv1 * temp_fv1 * temp_fv1));
}
