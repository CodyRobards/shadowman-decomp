s32 func_801176C0();

s32 func_801122B0(volatile void *arg0, u16 *arg1, s32 arg2, s32 arg3, s32 arg4) {
    s16 sp18 __attribute__((aligned(8)));
    u8 pad[8];
    f32 temp_fs0;
    f32 temp_fv0f;
    f32 temp_fv0f_2;
    f32 temp_fv1;
    s32 temp_fv1f;
    s32 var_s1;
    void *temp_a0;
    void *temp_a0_2;
    void *temp_s1;
    void *temp_v0;
    void *temp_v0_2;

    if (0) {
        pad[0] = 0;
    }
    var_s1 = arg4;
    sp18 = 0x140;
    temp_a0 = (*(void **)((s8 *)arg0 + 0));
    if (arg2 != 0) {
        if ((*(s32 *)((s8 *)arg0 + 0x1C)) != 0) {
            temp_v0 = (*(void *(**)(void *, s16 *, s32, s32))((s8 *)temp_a0 + 4))(temp_a0, &sp18, arg2, var_s1);
            temp_a0_2 = temp_v0;
            var_s1 = temp_v0; var_s1 += 8;
            (*(s32 *)((s8 *)temp_a0_2 + 0)) = (s32) ((sp18 & 0xFFFFFF) | 0x0A000000);
            (*(s32 *)((s8 *)temp_a0_2 + 4)) = (s32) ((*arg1 << 0x10) | ((arg2 * 2) & 0xFFFF));
        } else {
            temp_fv0f = *(f32 *)0x102320;
            if (temp_fv0f < (*(f32 *)((s8 *)arg0 + 0x18))) {
                (*(f32 *)((s8 *)arg0 + 0x18)) = temp_fv0f;
            }
            temp_fs0 = *(f32 *)0x102324;
            temp_fv1 = (f32) (s32) ((*(f32 *)((s8 *)arg0 + 0x18)) * temp_fs0) * *(f32 *)0x102328;
            temp_fv0f_2 = (*(f32 *)((s8 *)arg0 + 0x20)) + (temp_fv1 * (f32) arg2);
            temp_fv1f = (s32) temp_fv0f_2;
            (*(f32 *)((s8 *)arg0 + 0x18)) = temp_fv1;
            (*(f32 *)((s8 *)arg0 + 0x20)) = (f32) (temp_fv0f_2 - (f32) temp_fv1f);
            temp_v0_2 = (*(void *(**)(void *, s16 *, s32, s32))((s8 *)temp_a0 + 4))(temp_a0, &sp18, temp_fv1f, var_s1);
            do { temp_s1 = (void *)(temp_v0_2); } while (0); temp_s1 = (void *)((char *)temp_s1 + (s32)(8));
            (*(s32 *)((s8 *)temp_v0_2 + 0)) = (s32) ((u16) sp18 | 0x08000000);
            (*(s32 *)((s8 *)temp_v0_2 + 4)) = (s32) ((*arg1 << 0x10) | ((arg2 * 2) & 0xFFFF));
            (*(s32 *)((s8 *)temp_v0_2 + 8)) = (s32) (0x05000000 | (*(u8 *)((s8 *)arg0 + 0x27)) << 0x10 | (s32) ((*(f32 *)((s8 *)arg0 + 0x18)) * temp_fs0) & 0xFFFF);
            { { var_s1 = temp_s1 + 8; } }
            (*(s32 *)((s8 *)temp_s1 + 4)) = func_801176C0((*(s32 *)((s8 *)arg0 + 0x14)));
            (*(s32 *)((s8 *)arg0 + 0x24)) = 0;
        }
    }
    return var_s1;
}
