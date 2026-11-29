extern f32 func_80113BE0(f32);
extern s16 D_8006A710;
extern s32 D_80052774;
extern s16 D_8002C290, D_8002C292;
extern f32 D_80074BC0;
void func_802421A4(s32 arg0, void *arg1) {
    volatile u8 *base = (volatile u8 *)&D_8006A710;
    u8 *arg = (u8 *)arg1;
    u8 v = base[(arg0 & 0xFF) + 0xC];
    s16 t;
    switch (v) {
    case 0:
        D_8002C290 = (s16)(s32)(func_80113BE0(*(f32 *)(base + 4)) * (f32)(arg[4] << 6));
        D_8002C292 = (s16)(s32)(func_80113BE0(*(f32 *)(base + 8)) * (f32)(arg[5] << 6));
        break;
    case 1:
        D_8002C290 = 0;
        D_8002C292 = (s16)(s32)((f32)*(s16 *)base * *(f32 *)0x2027B8 * (f32)arg[5]);
        break;
    }
    t = *(s16 *)base - ((u16)D_80052774 << 3);
    *(s16 *)base = t;
    if (t < 0) *(s16 *)base = t + 0x1000;
    *(f32 *)(base + 4) += D_80074BC0 * *(f32 *)0x2027BC;
    *(f32 *)(base + 8) += D_80074BC0 * *(f32 *)0x2027C0;
}
