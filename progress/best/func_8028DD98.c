extern char D_80075568[];
extern void *D_8006A4FC;
extern void *D_8007AFF8;
extern char D_212078[];
extern s32 func_8026FCC4(s32, f32, s32, s32, f32, s32, f32);

typedef struct {
    s32 a0;
    f32 f0;
    f32 f1;
    f32 f2;
    f32 f3;
    s32 pad[3];
} Frame48;

s32 func_8028DD98(s32 arg0, f32 arg1) {
    void *p8007AFF8;
    char *__base_D_212078;
    Frame48 fr;
    f32 temp_fv0f;
    char *base;
    char *ap;
    char *cur;

    if (arg1 == 0.0f) {
        return 1;
    }
    base = D_80075568;
    p8007AFF8 = D_8007AFF8;
    ap = (char *)p8007AFF8;
    do { temp_fv0f = *(f32 *)0x2154E4;
    if (*(f32 *)(ap + 0x6C) != temp_fv0f) {
        *(f32 *)(ap + 0x6C) = temp_fv0f;
        *(s32 *)(ap + 0x44) &= ~0x400;
    }
    fr.f1 = *(f32 *)(base + 0x28) + *(f32 *)0x2154E8;
    cur = (char *)D_8006A4FC; } while (0);
    __base_D_212078 = D_212078;
    p8007AFF8 = D_8007AFF8;
    temp_fv0f = *(f32 *)(cur + 0x28) + *(f32 *)((*(u8 *)(((char *)p8007AFF8) + 0x40) * 0x6C) + (__base_D_212078 + 0x30)) + *(f32 *)0x2154EC;
    func_8026FCC4(*(s32 *)(base + 0x24), fr.f1, *(s32 *)(base + 0x2C), *(s32 *)(cur + 0x24), temp_fv0f, *(s32 *)(cur + 0x2C), *(f32 *)0x2154F0);
    return 0;
}
