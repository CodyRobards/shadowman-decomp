extern void func_80109318(s32, void *, s32);
extern f32 func_80113BE0(f32);
extern s32 D_8002DC50;
extern f32 D_8002DC54;
extern s32 D_80052768;
void func_8024A454(u8 *arg0) {
    u8 *s1 = *(u8 **)(arg0 + 8);
    u8 *s0 = *(u8 **)(s1 + 0x6C);
    s32 d = 450;
    f32 r;
    f32 f;
    s16 v;
    s32 m;
    if (*(s32 *)s0 == 0) {
        *(f32 *)(s0 + 4) = *(f32 *)(s1 + 0x18);
        *(f32 *)(s0 + 8) = *(f32 *)(s1 + 0x1C);
        *(f32 *)(s0 + 0xC) = *(f32 *)(s1 + 0x20);
        *(s32 *)s0 = 1;
    }
    v = *(s16 *)(s1 + 0x7A);
    if (v == 0) {
        m = D_80052768 % d;
        r = func_80113BE0((f32)m / (f32)d * *(f32 *)0x202E10);
        f = D_8002DC54;
    } else {
        m = (D_80052768 + v) % d;
        r = func_80113BE0((f32)m / (f32)d * *(f32 *)0x202E14);
        f = (f32)v;
    }
    f = *(f32 *)(s0 + 8) + r * f;
    if (*(f32 *)(s1 + 0x1C) < f) {
        if (*(s32 *)(s0 + 0x10) == -1) func_80109318(0x18E, s1 + 0x24, 0);
        *(s32 *)(s0 + 0x10) = 1;
    } else {
        if (*(s32 *)(s0 + 0x10) == 1) func_80109318(0x18E, s1 + 0x24, 0);
        *(s32 *)(s0 + 0x10) = -1;
    }
    *(f32 *)(s1 + 0x1C) = f;
}
