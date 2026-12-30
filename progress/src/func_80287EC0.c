u32 randomNext(void);
void transformVector(f32, f32, f32, f32 *, void *);
void spawn_spin_particle(f32 *, f32 *, f32 *, s32, f32, f32, s32);
void spawn_effect_at(f32 *, f32 *, void *, s32, s32, s32);
extern u8 D_217AAC[];
extern u8 *gBody;
extern u8 *gActor;

typedef struct { f32 x, y, z; } V287EC0;

void func_80287EC0(void)
{
    V287EC0 pos;
    V287EC0 vel;
    V287EC0 off;
    V287EC0 dir;
    f32 zero;
    f32 len;

    off.x = 0.0f;
    zero = off.x;
    len = *(f32 *)0x215064;
    off.y = *(f32 *)(gBody + 0x1C) - *(f32 *)0x215068;
    *(s32 *)&off.z = 0;
    transformVector(zero, zero, len, &pos.x, gBody + 0x34);
    pos.x += *(f32 *)(gBody + 0x24);
    pos.y += *(f32 *)(gBody + 0x28) + *(f32 *)0x21506C;
    pos.z += *(f32 *)(gBody + 0x2C);
    vel.x = zero;
    vel.y = zero;
    vel.z = zero;
    spawn_spin_particle(&pos.x, &vel.x, &off.x, 0x14, *(f32 *)0x215070, *(f32 *)0x215070, 0);
    randomNext();
    randomNext();
    transformVector(zero, zero, len, &dir.x, gBody + 0x34);
    spawn_effect_at(&pos.x, &dir.x, D_217AAC, 0, 1, gActor[0x40]);
}

