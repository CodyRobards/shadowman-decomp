u16 *func_801043F8(s32,s32,s32); s32 func_80104980(s32,void*,s32,s32*); s32 func_80104BC0(s32,s32); s32 func_8022FE7C(void*); s32 func_8023033C(void); s32 func_8023040C(s32); void *func_802304E0(s32); s32 func_80261428(s32,void*); s32 func_802615E4(s32,s32,s32); void func_802D0850(s32*,s32,s32); extern s32 D_20DC40; extern s32 D_8004AE18;
s32 func_80260CA0(s32 arg0, s32 arg1) {
    s16 count, n;
    s32 i;
    u16 *src, *dst;
    u8 *record;
    void *base;
    if (arg1 == -1) return 0;
    if (arg0 == 0) return 0;
    func_8023033C();
    func_8023040C(0);
    base = func_802304E0(func_80104BC0(arg0, arg1));
    do { do { func_80104980(arg1, base, arg0, &D_8004AE18); } while (0); } while (0);
    if (*(s16 *)base != 0x4572) return 0;
    if (*(s16 *)((u8 *)base + 2) != 0x7363) return 0;
    if (*(s16 *)((u8 *)base + 4) != 0x3031) return 0;
    src = (u16 *)((u8 *)base + 6);
    count = *(s16 *)src;
    src++;
    for (i = 0; i < count; i++) {
        if ((i & 4) != 0) func_802D0850(&D_20DC40, i, count);
        record = (u8 *)src - 4;
        n = *(s16 *)(record + 0x26);
        src = (u16 *)((u8 *)src + 0x24);
        if (n != 0) {
            dst = func_801043F8((n + 1) * 2, 2, 0);
            *(u16 **)record = dst;
            {
                s32 j;
                for (j = 0; j < *(s16 *)(record + 0x26); j++) *dst++ = *src++;
            }
            *dst++ = 0xFFFF;
            if ((*(u16 *)(record + 0x26) & 1) != 0) src++;
        } else {
            *(u16 **)record = 0;
        }
        func_80261428(1, record);
    }
    func_8022FE7C(base);
    do { do { func_802615E4(arg0, arg1, (u8 *)src - (u8 *)base); } while (0); } while (0);
    func_8023040C(1);
    return 1;
}
