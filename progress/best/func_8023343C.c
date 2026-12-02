extern s32 D_8005E9FC;
s32 func_8023646C(void);
s16 func_8023648C(s32 arg0);

void func_8023343C(u8 *arg0, s32 arg1) {
    u8 *s4;
    u8 *s2;
    s32 s5;
    s16 s0, s1, v0, a, b, c, d;

    s4 = arg0;
    s5 = arg1;
    s2 = arg0 + 0x24;
    loop_0: {
        *(s32 *)(s2 - 4) = 0;
        *(u16 *)(s2 - 0x22) = func_8023648C(D_8005E9FC);
        *(u16 *)s4 = func_8023648C(D_8005E9FC);
        *(u16 *)(s2 - 0xC) = func_8023648C(D_8005E9FC);
        *(u16 *)(s2 - 0xA) = func_8023648C(D_8005E9FC);
        *(u16 *)(s2 - 0x8) = func_8023648C(D_8005E9FC);
        *(u16 *)(s2 - 0x6) = func_8023648C(D_8005E9FC);
        s0 = func_8023648C(D_8005E9FC);
        s1 = func_8023648C(D_8005E9FC);
        do { v0 = func_8023648C(D_8005E9FC);
        a = *(u16 *)(s2 - 0xC);
        *(s16 *)(s2 - 0x18) = a - s0;
        b = *(u16 *)(s2 - 0xA);
        *(s16 *)(s2 - 0x16) = (s0) + (a); } while (0);
        *(s16 *)(s2 - 0x14) = b - s1;
        c = *(u16 *)(s2 - 0x8);
        *(s16 *)(s2 - 0x12) = b + s1;
        d = c + v0;
        *(s16 *)(s2 - 0x10) = c - v0;
        *(s16 *)(s2 - 0xE) = d;
        *(s8 *)(s2 - 0x1A) = func_8023646C();
        s4 += 0x28;
        *(s8 *)(s2 - 0x19) = func_8023646C();
        s5 -= 1;
        *(s8 *)s2 = func_8023646C();
        s2 += 0x28;
    } if (s5 != 0) { goto loop_0; }
}
