extern s32 D_8007DB88;

void func_80297174(void *arg0, f32 arg1) {
    f32 t, v, a20, a1c, k;
    s32 n, i;

    v = arg1;
    t = *(f32 *)((s8 *)&D_8007DB88 + 4) * *(f32 *)0x2158F8;
    n = (s32)t;
    n = n / 10;
    for (i = 1; i < n; i++) {
        v *= arg1;
    }
    a1c = *(f32 *)((s8 *)arg0 + 0x1C);
    a20 = *(f32 *)((s8 *)arg0 + 0x20);
    k = (*(f32 *)0x215900 - arg1) * ((f32)(s32)t * *(f32 *)0x2158FC);
    a1c = a1c * v;
    a20 = a20 * v;
    *(f32 *)((s8 *)arg0 + 0x20) = a20;
    *(f32 *)((s8 *)arg0 + 0x18) = *(f32 *)((s8 *)arg0 + 0x18) * v;
    *(f32 *)((s8 *)arg0 + 0x1C) = a1c;
    *(f32 *)((s8 *)arg0 + 0x18) = a1c - a1c * k;
    *(f32 *)((s8 *)arg0 + 0x20) = a20 - a20 * k;
}
