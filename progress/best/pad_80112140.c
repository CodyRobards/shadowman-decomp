void *pad_80112140(void *arg0_in, s32 arg1, s32 arg2, s32 arg3, void *arg4) {
    void * arg0;
    s32 i;
    s32 cnt;
    void **list;
    void *p;
    void *q;
    s32 len;
    void *(*cb)(void *, s32, s32, s32, void *);
    i = arg2;
    arg0 = arg0_in;
    arg0_in = 0;
    *(s32 *)arg4 = 0x02000440;
    len = i * 2;
    *((s32 *)arg4 + 1) = len;
    *((s32 *)arg4 + 2) = 0x02000580;
    q = (void *)((u8 *)arg4); q = (void *)((char *)q + (s32)(8));
    *((s32 *)q + 1) = len;
    p = (u8 *)q + 8;
    i = 0;
    cnt = *(s32 *)((u8 *)arg0 + 0x14);
    if (cnt > 0) {
        list = *(void ***)((u8 *)arg0 + 0x1C);
        do {
            void *obj = *list;
            do { list++; } while (0);
            { i++;
            cb = *(void *(**)(void *, s32, s32, s32, void *))((u8 *)obj + 4);
            q = cb(obj, arg1, arg2, arg3, p);
            *(s32 *)q = 0x08000000; }
            *((s32 *)q + 1) = len & 0xFFFF;
            *((s32 *)q + 2) = 0x0C007FFF;
            *((s32 *)((u8 *)q + 8) + 1) = 0x06C00440;
            *((s32 *)((u8 *)q + 8) + 2) = 0x0C007FFF;
            *((s32 *)((u8 *)q + 16) + 1) = 0x08000580;
            p = (u8 *)q + 24;
        } while (i < *(s32 *)((u8 *)arg0 + 0x14));
    }
    return p;
}
