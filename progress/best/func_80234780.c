extern void *func_80233CD8(s32, s32);
extern void func_8023A154();
extern void func_80234A0C(f32 *, f32 *, f32 *, void *);
extern s32 D_8002D2B4;
extern s32 D_8005EA14[];
extern void *D_8005EA2C;
extern void *D_8005E9EC;
extern u8 D_8005E910[];

void func_80234780(void) {
    f32 v[3];
    f32 a[3];
    f32 b[3];
    f32 c[3];
    f32 *base;
    void *t;
    f32 temp;

    t = func_80233CD8(D_8005EA14[0], D_8002D2B4);
    base = (f32 *)D_8005EA2C;
    temp = ((f32 *)t)[9];
    base[0xC] = base[0] - temp;
    base[0xD] = base[1] - ((f32 *)t)[10];
    base[0xE] = base[2] - ((f32 *)t)[11];
    D_8005E9EC = t;
    func_80234A0C(v, a, b, (void *)D_8005E910);
}
