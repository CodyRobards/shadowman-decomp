typedef struct { f32 x, y, z; } Vec;
typedef struct { u8 pad[0x2C]; f32 max, cur; u8 pad34[0x20]; Vec pos; } Obj;
typedef struct { u8 pad[8]; f32 f8; f32 fC; f32 f10; } Def;
f32 func_8022EBE8(f32); void func_802A6448(Obj *); void func_802A6808(Obj *); void func_802A7E94(Vec *, s32 *, f32, u32, s32, s32, s32);
extern Def *D_217C14; extern s32 D_80036B1C; extern Vec *D_8005EA2C; extern f32 D_8007DB8C;
void func_802B4E28(Obj *o) {
    Def *d; f32 a, b;
    func_802A6808(o);
    d = D_217C14; a = d->f10; b = d->f8;
    D_8005EA2C->x += func_8022EBE8(20.0f);
    D_8005EA2C->y += func_8022EBE8(20.0f);
    D_8005EA2C->z += func_8022EBE8(20.0f);
    func_802A7E94(&o->pos, &D_80036B1C, b - o->cur / o->max * b, (u32) (a / o->max), 1, 0x21, 0);
    o->cur -= D_8007DB8C;
    if (o->cur <= 0.0f) { o->cur = 0.0f; }
    if (o->cur <= 0.0f) { func_802A6448(o); }
}
