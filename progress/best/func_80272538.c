f32 func_802701A4(f32, f32, s32, s32, f32, f32, f32);
s32 func_8029224C(void);
extern s32 D_80036944;
extern void *D_8006A4FC;

s32 func_80272538(s32 arg0) {
    s32 op;
    void *t;
    s32 saved;

    do { arg0 &= 0xFF;
    saved = arg0;
    saved = saved * 0x34;
    func_8029224C(); } while (0);
    op = D_80036944;
    t = (void *)(saved + op);
    return (func_802701A4(*(f32 *)((s8 *)t + 4), *(f32 *)((s8 *)t + 8), *(s32 *)((s8 *)t + 0xC), *(s32 *)((s8 *)D_8006A4FC + 0x24), *(f32 *)((s8 *)D_8006A4FC + 0x28), *(f32 *)((s8 *)D_8006A4FC + 0x2C), *(f32 *)((s8 *)t + 0x10)) != 0.0f) ? 1 : 0;
}
