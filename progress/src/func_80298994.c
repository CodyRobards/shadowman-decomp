typedef struct { f32 x, y, z; } V3;
typedef struct { s32 a, b; } Buf;
typedef struct { V3 pos; V3 vel; u8 pad18[0x2C]; Buf *unk44; s32 unk48; f32 unk4C; f32 unk50; f32 unk54; } Obj;
s32 allocZeroedBlock(s32, s32, s32);
f32 randomOffset(f32);
Obj *spawn_particle(V3 *, V3 *, s32 *);
void *spawn_jittered_particle(void *, f32 *);
extern s32 D_80036CC8;

void func_80298994(V3 *arg0, V3 *arg1) {
    Obj *obj;
    Buf *buf;
    V3 p;
    V3 v;
    u32 i;
    f32 a;
    f32 b;
    f32 c;

    obj = spawn_particle(arg0, NULL, &D_80036CC8);
    if (obj != NULL) {
        obj->unk4C = *(f32 *)0x2159DC;
        buf = (Buf *)allocZeroedBlock(0x84, 2, 0);
        obj->unk44 = buf;
        if (buf != NULL) {
            i = 0;
            a = *(f32 *)0x2159E0;
            b = *(f32 *)0x2159E4;
            c = *(f32 *)0x2159E8;
            obj->vel = *arg1;
            obj->unk50 = c;
            obj->unk54 = c;
            buf->a = 0;
            buf->b = 0;
            do {
                v.x = randomOffset(a);
                v.y = randomOffset(a);
                v.z = randomOffset(a);
                p = obj->pos;
                p.x += randomOffset(b);
                p.y += randomOffset(b);
                i++;
                p.z += randomOffset(b);
                spawn_jittered_particle(&p, &v.x);
            } while (i < 0x20);
        }
    }
}
