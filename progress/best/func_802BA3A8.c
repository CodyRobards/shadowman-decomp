void func_8023A0DC(f32, f32, f32, void *, void *);
extern void *D_80075558;
extern u8 D_80075598[];

void func_802BA3A8(f32 arg0, f32 arg1, f32 arg2) {
    f32 t[3];
    f32 k;
    f32 *f;
    s16 *g;

    func_8023A0DC(arg0, arg1, arg2, t, D_80075598 + 4);
    k = *(f32 *)0x217F34;
    f = (f32 *)(D_80075598 + 4 - 0x34);
    f[9] = f[9] + t[0];
    f[10] = f[10] + t[1];
    f[11] = f[11] + t[2];
    g = D_80075558;
    g[0x38 / 2] = (s16)(s32)((f32)g[0x38 / 2] - arg0 * k);
    g[0x3A / 2] = (s16)(s32)((f32)g[0x3A / 2] - arg1 * k);
    g[0x3C / 2] = (s16)(s32)((f32)g[0x3C / 2] - arg2 * k);
}
