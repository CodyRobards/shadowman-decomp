u32 randomNext(void);
void transformVector(f32, f32, f32, void *, void *);
f32 func_802759C4(f32);
s32 spawn_spin_particle(void *, void *, void *, s32, f32, f32, s32);
s32 spawn_effect_at(void *, void *, void *, s32, s32, s32);
typedef struct { f32 x, y, z; } V823;
typedef struct { u8 pad0[0x1C]; f32 height; u8 pad20[4]; V823 pos; u8 pad30[4]; f32 mtx[9]; } O823;
typedef struct { u8 pad0[0x24]; V823 pos; } P823;
extern s32 D_217B6C;
extern O823 *gBody;
extern P823 gCamera;
extern u8 *gActor;
static inline s32 rnd823(u16 n) { return (s32)randomNext() % n; }
void func_802823C4(f32 arg0, f32 arg1, f32 arg2) {
    V823 pos; V823 vel; V823 off; V823 dir; f32 zero; f32 rad;
    *(s32 *)&off.x = 0;
    off.y = gBody->height - *(f32 *)0x214BCC;
    off.z = 0.0f;
    zero = off.x;
    transformVector(arg0, zero, arg2, &pos, gBody->mtx);
    pos.x += gBody->pos.x;
    pos.y += gBody->pos.y - arg1;
    pos.z += gBody->pos.z;
    vel.x = zero; vel.y = zero; vel.z = zero;
    rad = *(f32 *)0x214BD0;
    spawn_spin_particle(&pos, &vel, &off, 0x14, rad, rad, 0);
    if (zero < arg0 && arg0 < *(f32 *)0x214BD4) {
        f32 a; s32 b; f32 half;
        a = (f32)(rnd823(60) + 1);
        b = rnd823(60);
        half = *(f32 *)0x214BD8;
        a -= half;
        dir.x = (gCamera.pos.x - gBody->pos.x) + a;
        { f32 bf; bf = (f32)(b + 1) - half; dir.y = (gCamera.pos.y - gBody->pos.y - *(f32 *)0x214BDC) + bf; }
        dir.z = (gCamera.pos.z - gBody->pos.z) - a;
    } else {
        transformVector(arg0, 0.0f, arg2, &dir, gBody->mtx);
    }
    dir.y = func_802759C4(dir.y);
    spawn_effect_at(&pos, &dir, &D_217B6C, 0, 1, gActor[0x40]);
}
