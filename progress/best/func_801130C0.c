typedef struct { u32 w0, w1; } Gfx;
extern void func_80116750(void *, void *, int);
extern int D_1023D0;
extern int D_1023D4;

Gfx *func_801130C0(void *arg0, void *arg1, s32 arg2, void *arg3, s32 arg4) {
    void *obj = *(void **)arg0;
    Gfx *g;
    if (obj == 0) {
        func_80116750(&D_1023D0, &D_1023D4, 0x22);
    }
    do { do { g = ((Gfx *(*)(void *, void *, s32, void *, s32))(*(void **)((u8 *)obj + 4)))(obj, arg1, arg2, arg3, arg4); } while (0);
    {
        Gfx *_g = g++;
        _g->w0 = 0x08000000;
        _g->w1 = (arg2 * 2) & 0xFFFF;
    }
    {
        Gfx *_g = g++;
        _g->w0 = 0x0D000000;
        _g->w1 = 0x04400580;
    }
    {
        Gfx *_g = g++;
        _g->w0 = 0x08000000;
        _g->w1 = (arg2 * 4) & 0xFFFF;
    }
    { Gfx *__fence_g; do { __fence_g = g; } while (0); __fence_g->w0 = 0x06000000; } } while (0);
    g->w1 = *(s32 *)((u8 *)arg0 + 0x14);
    return g + 1;
}
