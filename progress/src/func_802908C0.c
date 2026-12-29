void transformVector(f32, f32, f32, f32 *, void *);
void turn_body_yaw(f32);
void func_80276EC0(f32, f32, f32, s32);
extern void *gBody;
extern void *gActor;
typedef struct {
    u8 pad[12];
    f32 x, y, z;
} Position908C0;
void func_802908C0(f32 arg0)
{
    f32 out[3];
    Position908C0 *p;

    transformVector(0.0f, 0.0f, arg0, out, (char *)gBody + 0x34);
    p = gBody;
    p->x = out[0];
    func_80276EC0(p->x, p->y, p->z = out[2], 0x10);
    if (*(u8 *)((char *)gActor + 0x39)) {
        turn_body_yaw(*(f32 *)0x2156B0);
    }
}
