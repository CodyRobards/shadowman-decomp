extern u8 D_100F80[], D_20E204[], D_8002D200[], D_80075AA8[];
extern void func_8021F8CC(f32, f32, void *, s32, s32, s32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_801186D0(void *, void *, s32);
extern void func_80221CE8(void *, void *, s32, s16, s32, s32, f32, f32);

s32 func_80269374(void) {
    u8 sp40[0x18];
    u8 sp58[4];
    f32 temp_f20 = *(f32 *)0x20E20C;
    *(s32 *)sp58 = D_80075AA8[0x6B] | 0x80808000;
    func_8021F8CC(*(f32 *)0x20E210, *(f32 *)(D_80075AA8 + 4) + temp_f20, D_8002D200 + 4, 0x80808000, 0, 0,
        *(f32 *)(D_8002D200), *(f32 *)(D_8002D200 + 4), 0x18, 0x18,
        ((s32 *)*(u8 **)(D_80075AA8 + 0xC))[1] + 0x200, ((s32 *)*(u8 **)(D_80075AA8 + 0xC))[1], 0, 1,
        sp58[0], sp58[1], sp58[2], sp58[3]);
    func_801186D0(sp40, D_20E204, *(s32 *)(D_80075AA8 + 0x8C));
    {
        f32 temp_f2 = *(f32 *)0x20E218;
        func_80221CE8(D_100F80, sp40, 0x1A, (s16)(*(f32 *)(D_80075AA8 + 4) + temp_f20 + *(f32 *)0x20E214), 0, *(s32 *)sp58, temp_f2, temp_f2);
    }
    return 1;
}
