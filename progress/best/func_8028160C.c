s32 func_80109918(void *a, s32 b, s32 c);
void func_8027003C(void);
void func_8027006C(void);
extern char D_212078[];
extern void *D_8006A4FC;
extern void *D_8007AFF8;

void func_8028160C(void) {
    char *a;
    char *b;
    f32 v;
    u32 upd2;
    func_8027003C();
    a = (char *)D_8006A4FC;
    b = (char *)D_8007AFF8;
    *(f32 *)(a + 0x28) -= *(f32 *)0x214B04;
    { s32 andMask = ~0x40; andMask &= *(u32 *)(b + 0x48); *(u32 *)(b + 0x48) = andMask; }
    upd2 = *(u32 *)(b + 0x44);
    upd2 |= 0x4080;
    *(u32 *)(b + 0x44) = upd2;
    {
        char *p = D_212078 + *(u8 *)(b + 0x40) * 0x6C;
        v = *(f32 *)(p + 0x34);
    }
    *(s16 *)(b + 0xA0) = (s16)v;
    *(s32 *)(((char *)D_8007AFF8) + 0x108) = func_80109918(a + 0x24, 0x7F, 0xE1);
    func_8027006C();
}
