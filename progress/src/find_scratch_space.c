extern void *gHeapBlockHead;

s32 find_scratch_space(s32 arg0) {
    void *p = gHeapBlockHead;
    s32 size = (arg0 + 3) & ~3;
    s32 w;
    s32 pad;
    s32 used;

    while (p != NULL) {
        w = *(s32 *)((u8 *)p + 8);
        pad = 4 - (w & 3);
        used = *(s32 *)((u8 *)p + 0xC) & 0xFFFFFF;
        if (used >= pad && (u32)(used - pad) >= (u32)size) {
            return (w + 3) & ~3;
        }
        p = *(void **)p;
    }
    return 0;
}

