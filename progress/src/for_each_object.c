extern s32 gActiveModelId;
extern s32 *D_80030C54;
extern void **gTeamListHeads;

void for_each_object(void (*arg0)(void *, void *)) {
    void *p;
    s32 *s;
    void *next;
    void *cb;

    p = *(void **)gTeamListHeads[gActiveModelId];
    while (p != NULL) {
        cb = *(void **)((u8 *)p + 8);
        next = *(void **)p;
        if (cb != NULL) {
            arg0(p, cb);
        }
        p = next;
    }
    {
        s32 i;
        s = D_80030C54 + (gActiveModelId << 3);
        for (i = 0; s[i] != -1; i++) {
            p = *(void **)gTeamListHeads[s[i]];
            while (p != NULL) {
                cb = *(void **)((u8 *)p + 8);
                next = *(void **)p;
                if (cb != NULL && (*(u16 *)((u8 *)cb + 0x7E) & 0x20)) {
                    arg0(p, cb);
                }
                p = next;
            }
        }
    }
}
