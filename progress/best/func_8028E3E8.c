s32 func_8023A0DC(f32, f32, f32, f32 *, void *);
s32 func_8023B094(void *);
s32 func_80276EC0(f32, f32, f32, s32);
extern s32 D_80052770[];
extern u8 *D_8006A4FC;
void func_8028E3E8(f32 arg0, f32 arg1, f32 arg2, f32 arg3) {
    f32 v[3];
    f32 x, y, z, ax, ay, az, t, n;
    x = *(f32 *)(D_8006A4FC + 0xC);
    y = *(f32 *)(D_8006A4FC + 0x10);
    z = *(f32 *)(D_8006A4FC + 0x14);
    func_8023B094(D_8006A4FC);
    func_8023A0DC(arg0, arg1, arg2, v, D_8006A4FC + 0x34);
    ax = 0.0f; ay = 0.0f; az = 0.0f; t = 0.0f;
    n = (f32) D_80052770[1];
    if (n > 0.0f) {
        do {
            x = (x + v[0] * *(f32 *)0x215520) * arg3;
            y = (y + v[1] * *(f32 *)0x215520) * arg3;
            z = (z + v[2] * *(f32 *)0x215520) * arg3;
            t += *(f32 *)0x215524;
            ax += x; ay += y; az += z;
        } while (t < n);
    }
    *(f32 *)(D_8006A4FC + 0xC) = x;
    *(f32 *)(D_8006A4FC + 0x10) = y;
    *(f32 *)(D_8006A4FC + 0x14) = z;
    func_80276EC0(ax, ay, az, 0x60);
}
