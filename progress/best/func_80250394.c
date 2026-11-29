extern s32 D_8002DCB8;
extern f32 D_8002DCB0, D_8002DCB4, D_8002DC8C;
extern char D_8002DC88[], D_8002DCA4[], D_8004AEA0[];
s32 func_80230EC0();
s32 func_80236A18();
s32 func_80239AEC();
s32 func_80250524();
s32 func_80263D48();
s32 func_8029FB2C(s32, f32, f32, s32, s32, s32);

typedef struct { s32 x, y, z; } W3;

void func_80250394(void *arg0) {
    char sp18[0x30];
    f32 sp48[3], sp58[3], sp68[3];
    W3 sp78;
    f32 t0, t1, t2, t3, t4;
    s32 v;
    void *a, *s3;
    char pad[8];

    if (0) pad[0] = 0;
    s3 = *(void **)((char *)arg0 + 8);
    if (*(s16 *)((char *)arg0 + 0x16) == 0) {
        v = func_80230EC0(D_8004AEA0, 0xF0);
        a = D_8002DC88 + 4;
        t0 = *(f32 *)0x2031C0;
        *(s32 *)((char *)a + 0x14) = v;
        D_8002DCB8 = v;
        *(s32 *)((char *)a + 0xC) = 0;
        D_8002DCB0 = *(f32 *)0x2031C4;
        *(f32 *)((char *)a + 0x10) = t0;
        D_8002DCB4 = t0;
        func_80250524(a);
        return;
    }
    func_80263D48(D_8002DC88 + 4);
    func_80263D48(D_8002DCA4);
    *(f32 *)((char *)s3 + 0x24) = D_8002DC8C;
    *(f32 *)((char *)s3 + 0x28) = *(f32 *)(D_8002DC88 + 8) - *(f32 *)0x2031C8;
    *(f32 *)((char *)s3 + 0x2C) = *(f32 *)(D_8002DC88 + 0xC);
    func_80236A18(D_8002DC88 + 4, D_8002DCA4, (char *)s3 + 0x18);
    *(f32 *)((char *)s3 + 0x1C) -= *(f32 *)0x2031CC;
    sp78 = *(W3 *)((char *)s3 + 0x18);
    func_80239AEC(&sp78, sp18);
    t1 = *(f32 *)0x2031D0;
    t2 = *(f32 *)(sp18 + 8) * t1;
    t3 = *(f32 *)(sp18 + 0x14) * t1;
    t4 = *(f32 *)(sp18 + 0x20) * t1;
    sp48[1] = 0;
    sp48[0] = 0;
    sp48[2] = t1;
    sp58[1] = t3;
    sp58[2] = t4;
    sp58[0] = t2;
    sp68[0] = *(f32 *)((char *)s3 + 0x24) + t2;
    sp68[1] = *(f32 *)((char *)s3 + 0x28) + t3;
    sp68[2] = *(f32 *)((char *)s3 + 0x2C) + t4;
    func_8029FB2C(sp68, 2.0f, 600.0f, 255, 255, 255);
}
