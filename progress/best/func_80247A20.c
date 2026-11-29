extern s32 D_8002DC48;
extern s32 D_80052770[];
extern u16 D_80072D18[];
extern f32 D_80073390[];
extern s32 D_80074BF4;
extern f32 D_80074BC0;
extern void func_8025B6C0(void *, s32, s32, s32);
extern void func_8025BF10(void *);

void func_80247A20(void *arg0, u16 *arg1, s32 arg2) {
    s32 i, j;
    s32 count;
    u8 *hdr;
    u8 *rec;
    s16 *verts;
    s32 *cnt;
    f32 cx, cy, cz;
    f32 dx, dy, dz;
    f32 r;

    if (D_80074BF4 & 2) {
        hdr = *(u8 **)((u8 *)arg0 + 8);
        rec = *(u8 **)(hdr + 0x64);
        verts = (s16 *)*(s32 *)(rec + 0x18);
        for (i = 0; i < 0; i++) {}
        func_8025B6C0(arg0, (s32)arg1, arg2, (s32)verts);
        D_8002DC48 -= *(cnt = &D_80052770[1]);
        if (D_8002DC48 <= 0) {
            D_8002DC48 = 0;
            func_8025BF10(arg0);
        }
    }
}
