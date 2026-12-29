void *func_80233CD8(void *, s32);
extern void *D_8005E9EC;
extern void *gObjectList;
extern s32 gActiveModel;

void func_80233DC4(void) {
    s32 *node;
    s32 *inner;
    void *r;
    s32 v;
    s32 cond;

    node = *(s32 **)gObjectList;
    if (*node != 0) {
        do {
            inner = *(s32 **)(*(s32 *)((s8 *)node + 8) + 0x6C);
            r = func_80233CD8(gObjectList, *inner);
            v = *(s32 *)((s8 *)r + 0x64);
            node = *(s32 **)node;
            cond = *node;
            D_8005E9EC = r;
            gActiveModel = v;
        } while (cond != 0);
    }
}

