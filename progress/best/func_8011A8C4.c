f32 func_801132A0(f32);
f32 func_80113BE0(f32);
extern f32 D_800506D0[];
extern f32 D_800508D0[];
extern f32 D_80050AD0[];
extern f32 D_80050CD0[];
extern f32 D_80050ED0[];

void func_8011A8C4(void) {
    f32 t;
    f32 a;
    f32 b;
    s16 i;
    f32 step;
    f32 base;
    f32 scale;
    f32 step2;

    step2 = *(f32 *)0x102860;
    base = *(f32 *)0x102864;
    do { scale = *(f32 *)0x102868;
    for (i = 0; i < 0x80; i++) {
        t = (((f32)i * step2) + base) * scale;
        D_800506D0[i] = func_801132A0(t);
        D_800508D0[i] = func_80113BE0(t);
        D_80050ED0[i] = 0;
    } } while (0);
    step = *(f32 *)0x10286C;
    for (i = 0; i < 0x80; i++) {
        t = (f32)i * step;
        a = func_801132A0(t);
        b = func_80113BE0(t);
        D_80050AD0[i] = a + b;
        D_80050CD0[i] = b - a;
    }
}
