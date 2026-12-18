extern char D_80036664[];
extern char D_80075568[];
u32 func_80113AD0(void);
void func_80291C08(char *, void *);
typedef struct { f32 x, y, z; } Vec3;

void func_80291F6C(void) {
    Vec3 v;
    f32 hold;
    s32 r;
    s32 n;
    char *base;

    base = D_80075568;
    n = 61;
    v = *(Vec3 *)(base + 0x24);
    r = (s32)func_80113AD0() % n;
    hold = (f32)r;
    r = (s32)func_80113AD0() % n;
    {
        f32 center = *(f32 *)0x2157C8;
        f32 dz;
        f32 y;
        v.x += hold - center;
        y = v.y;
        dz = (f32)r - center;
        v.z += dz;
        v.y = *(f32 *)0x2157CC + y;
    }
    func_80291C08(D_80036664, &v);
}
