extern u8 D_8007DB78[];
extern s32 D_800305B8;
extern s32 D_80045C08;
extern s32 D_21A15C[];
extern s32 D_218F8C[];
extern f32 D_219B90[];
extern s32 func_802D2E34(s32);

void func_802D2EA4(u8 *arg0) {
    f32 *__base_D_219B90;
    s32 count = 0;
    s32 *p;
    f32 *e;
    f32 a, b, c, d, f, g;

    if ((u32)(D_8007DB78[0x8C] - 4) < 2) {
        count = D_21A15C[D_800305B8 * 5 + 4];
    } else if (D_8007DB78[0x8D] == 0) {
        count = D_80045C08;
    } else if (D_218F8C[-7197] != 0) {
        p = D_218F8C;
        for (;;) {
            if (func_802D2E34(*p)) {
                break;
            }
            p += 3;
            if (*p == 0) {
                break;
            }
            count++;
        }
    }
    e = (__base_D_219B90 = D_219B90) + count * 6;
    a = e[0];
    b = e[1];
    c = e[2];
    d = e[3];
    f = e[4];
    g = e[5];
    *(f32 *)(arg0 + 0x24) = a;
    *(f32 *)(arg0 + 0x28) = b;
    *(f32 *)(arg0 + 0x2C) = c;
    *(f32 *)(arg0 + 0x18) = d;
    *(f32 *)(arg0 + 0x1C) = f;
    *(f32 *)(arg0 + 0x20) = g;
}
