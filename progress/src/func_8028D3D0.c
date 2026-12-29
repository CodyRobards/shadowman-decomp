typedef struct { f32 x, y, z; } V3;
void transformVector(f32, f32, f32, V3 *, void *);
s32 spawn_effect_at();
extern s32 D_217C2C;
extern char *gBody;
extern char gCamera[];
extern char *gActor;
void func_8028D3D0(void)
{
    V3 out;
    V3 off;
    V3 delta;
    f32 k = *(f32 *)0x215420;
    f32 z;
    char *base;

    off.x = 0.0f;
    off.y = *(f32 *)(gBody + 0x1C) - k;
    off.z = 0.0f;
    z = off.x;
    transformVector(z, z, 250.0f, &out, gBody + 0x34);
    out.x += *(f32 *)(gBody + 0x24);
    out.y += *(f32 *)(gBody + 0x28);
    out.z += *(f32 *)(gBody + 0x2C);
    base = gCamera;
    delta.x = *(f32 *)(base + 0x24) - *(f32 *)(gBody + 0x24);
    delta.y = *(f32 *)(base + 0x28) - (*(f32 *)(gBody + 0x28) - k);
    delta.z = *(f32 *)(base + 0x2C) - *(f32 *)(gBody + 0x2C);
    spawn_effect_at(&out, &delta, &D_217C2C, 0, 1, *(u8 *)(gActor + 0x40));
}
