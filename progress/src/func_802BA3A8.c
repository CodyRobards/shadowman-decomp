extern char gCameraMatrix[];
void transformVector(f32, f32, f32, void *, void *);
extern void *gCameraTargets;
extern u8 gCameraTransform[];

void func_802BA3A8(f32 arg0, f32 arg1, f32 arg2) {
    f32 t[3];
    f32 *f;
    s16 *g;
    f32 x, y, z;

    transformVector(arg0, arg1, arg2, t, ((u8 *)&gCameraMatrix));
    arg0 *= *(f32 *)0x217F34;
    arg1 *= *(f32 *)0x217F34;
    arg2 *= *(f32 *)0x217F34;
    f = (f32 *)(((u8 *)&gCameraMatrix) - 0x34);
    x = f[9] + t[0];
    y = f[10] + t[1];
    z = f[11] + t[2];
    f[9] = x;
    f[10] = y;
    f[11] = z;
    g = gCameraTargets;
    g[0x38 / 2] = g[0x38 / 2] - arg0;
    g[0x3A / 2] = g[0x3A / 2] - arg1;
    g[0x3C / 2] = g[0x3C / 2] - arg2;
}

