typedef struct { f32 x, y, z; } V8028D;
typedef struct { u8 pad0[0x1C]; f32 unk1C; u8 pad20[4]; V8028D pos; u8 pad30[4]; u8 mtx[4]; } O8028D;
typedef struct { u8 pad0[0xC]; V8028D vel; u8 pad18[0xC]; V8028D pos; } G8028D;
typedef struct { u8 pad0[0x40]; u8 unk40; u8 pad41[0x57]; u16 unk98; } P8028D;
extern O8028D *gBody;
extern G8028D gCamera;
extern P8028D *gActor;
extern u8 D_217BEC[];
extern u8 D_217C4C[];
void transformVector(f32, f32, f32, V8028D *, void *);
void spawn_effect_at(V8028D *, V8028D *, void *, s32, s32, s32);

void func_8028D27C(void) {
    V8028D p;
    V8028D in;
    V8028D d;
    f32 shift = *(f32 *)0x215418;
    f32 scale;
    f32 z;

    in.x = 0.0f;
    in.y = gBody->unk1C - shift;
    in.z = 0.0f;
    z = in.x;
    transformVector(z, z, 250.0f, &p, gBody->mtx);
    p.x += gBody->pos.x;
    p.y += gBody->pos.y;
    p.z += gBody->pos.z;
    scale = *(f32 *)0x21541C;
    d.x = gCamera.pos.x - gBody->pos.x;
    d.y = gCamera.pos.y - (gBody->pos.y + shift);
    d.z = gCamera.pos.z - gBody->pos.z;
    d.x += gCamera.vel.x * scale;
    d.y += gCamera.vel.y * scale;
    d.z += gCamera.vel.z * scale;
    if (gActor->unk98 == 0) {
        spawn_effect_at(&p, &d, D_217BEC, 0, 1, gActor->unk40);
    } else {
        spawn_effect_at(&p, &d, D_217C4C, 0, 1, gActor->unk40);
    }
}


