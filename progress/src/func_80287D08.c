u32 randomNext(void);
void transformVector(f32, f32, f32, f32 *, void *);
f32 clamp_f32_symmetric(f32);
void spawn_spin_particle(f32 *, f32 *, f32 *, s32, f32, f32, s32);
void spawn_effect_at(f32 *, f32 *, void *, s32, s32, s32);
extern u8 D_217AAC[];
extern u8 *gBody;
extern u8 *gActor;

typedef struct { f32 x, y, z; } V287D08;
typedef struct { u8 pad[0x24]; V287D08 pos; } O287D08;
extern O287D08 gCamera;

static inline s32 rnd287D08(u16 n)
{
    return (s32)randomNext() % n + 1;
}

void func_80287D08(void)
{
    V287D08 pos;
    V287D08 vel;
    V287D08 off;
    V287D08 dir;
    f32 zero;
    f32 a;
    f32 b;

    off.x = 0.0f;
    zero = off.x;
    off.y = *(f32 *)(gBody + 0x1C) - *(f32 *)0x215050;
    *(s32 *)&off.z = 0;
    transformVector(zero, zero, 110.0f, &pos.x, gBody + 0x34);
    pos.x += *(f32 *)(gBody + 0x24);
    pos.y += *(f32 *)(gBody + 0x28) + *(f32 *)0x215054;
    pos.z += *(f32 *)(gBody + 0x2C);
    vel.x = zero;
    vel.y = zero;
    vel.z = zero;
    spawn_spin_particle(&pos.x, &vel.x, &off.x, 0x14, *(f32 *)0x215058, *(f32 *)0x215058, 0);
    a = rnd287D08(60);
    b = rnd287D08(60);
    a -= *(f32 *)0x21505C;
    b -= *(f32 *)0x21505C;
    dir.x = (gCamera.pos.x - ((O287D08 *)gBody)->pos.x) + a;
    dir.y = (gCamera.pos.y - ((O287D08 *)gBody)->pos.y - *(f32 *)0x215060) + b;
    dir.z = (gCamera.pos.z - ((O287D08 *)gBody)->pos.z) - a;
    dir.y = clamp_f32_symmetric(dir.y);
    spawn_effect_at(&pos.x, &dir.x, D_217AAC, 0, 1, gActor[0x40]);
}

