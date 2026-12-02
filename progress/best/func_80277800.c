s32 func_80109D88(void);
s32 func_80237AA8(s32, void *);
s32 func_8023DF7C(void *, void *, s32, s32, s32, s32);
s32 func_802D0B28(s32, s32, s32);
extern s32 D_209890;
extern s32 D_8002D2B4;
extern s32 D_800305F8;
extern s32 D_800312C0;
extern s32 D_8005276C;
extern void *D_8005E9EC;
extern void *D_8005E9F0;
extern s32 D_8005EA14;
extern s32 D_8006973C;
extern s32 D_800698A0;
extern s32 D_80074BB0;
extern s32 D_80074F70;
extern s32 D_800752D8;
extern s32 D_80075518;
extern s32 D_80075568;

void func_80277800(s32 arg0) {
    char *p;
    char *src;
    char *q;
    char *r;
    f32 v;
    s32 temp;
    s16 cond;

    func_80109D88();
    D_8005276C = 1;
    func_802D0B28(D_8005EA14, arg0, 1);

    p = (char *)&D_80075568;
    src = (char *)D_8005E9EC;
    *(s8 *)(p + 0x71) = arg0;
    v = *(f32 *)(src + 0x24);
    D_8002D2B4 = arg0;
    *(f32 *)(p + 0x24) = v;
    q = (char *)&D_800752D8;
    *(f32 *)q = v;
    r = (char *)&D_80074F70;
    *(f32 *)r = v;
    v = *(f32 *)(src + 0x28);
    *(f32 *)(p + 0x28) = v;
    *(f32 *)(q + 4) = v;
    *(f32 *)(r + 4) = v;
    v = *(f32 *)(src + 0x2C);
    D_800305F8 = 0;
    *(s32 *)(p + 0x18) = 0;
    *(s32 *)(p + 0x20) = 0;
    *(s32 *)(p + 0xC) = 0;
    *(s32 *)(p + 0x10) = 0;
    *(s32 *)(p + 0x14) = 0;
    *(s32 *)(p + 0x68) = 0;
    *(f32 *)(p + 0x2C) = v;
    *(f32 *)(q + 8) = v;
    *(f32 *)(r + 8) = v;

    cond = ((s16 *)((char *)&D_209890 + D_80074BB0 * 0x34))[4];
    if (cond == 1) {
        func_8023DF7C(p, &D_80075518, 0, 0xA, 0, 2);
    }

    temp = *(s32 *)((char *)D_8005E9F0 + 0x10);
    D_800312C0 = 0x64;
    if (temp != 0) {
        D_800698A0 = temp;
        D_8006973C = *(s16 *)((char *)D_8005E9F0 + 0x1C);
        func_80237AA8(temp, D_8005E9F0);
    }
}
