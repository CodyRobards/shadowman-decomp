typedef struct { f32 x, y, z; } V3;
typedef struct { u8 pad0[0x1C]; f32 f1C; u8 pad20[4]; V3 pos; u8 pad30[4]; u8 rot[4]; } Obj;
s32 randomNext();
f32 yaw_between_points(V3 *, V3 *);
void transformVector(f32, f32, f32, V3 *, void *);
void turn_body_yaw(f32);
void spawn_spin_particle(V3 *, V3 *, V3 *, s32, f32, f32, s32);
void spawn_effect_at(V3 *, V3 *, void *, s32, s32, s32);
extern char D_217B6C[];
extern Obj *gBody;
extern Obj gCamera;
extern u8 *gActor;

void func_8027ACC4(f32 arg0, f32 arg1, f32 arg2) {
    V3 out;
    V3 pos;
    V3 zv;
    V3 off;
    V3 rot;
    f32 zero;
    f32 ang;
    f32 t;
    s32 n = 20;
    s32 a;
    s32 b;

    turn_body_yaw(*(f32 *)0x2144D8);
    *(s32 *)&rot.x = 0;
    *(s32 *)&rot.z = 0;
    rot.y = gBody->f1C - *(f32 *)0x2144DC;
    zero = rot.x;
    transformVector(arg0, zero, arg2, &off, gBody->rot);
    off.x += gBody->pos.x;
    off.y += gBody->pos.y - arg1;
    off.z += gBody->pos.z;
    zv.x = zero;
    zv.y = zero;
    zv.z = zero;
    spawn_spin_particle(&off, &zv, &rot, 0x14, *(f32 *)0x2144E0, *(f32 *)0x2144E0, 0);
    pos.x = gCamera.pos.x;
    pos.y = gCamera.pos.y;
    pos.z = gCamera.pos.z;
    randomNext();
    randomNext();
    ang = gBody->f1C - yaw_between_points(&pos, &gBody->pos);
    if (ang < zero) {
        ang += *(f32 *)0x2144E4;
    }
    if (*(f32 *)0x2144E8 < ang) {
        ang -= *(f32 *)0x2144E8;
    }
    do { do { if (*(f32 *)0x2144EC < ang && ang < *(f32 *)0x2144F0) {
        s32 n = 20;
        a = (s32)randomNext() % n + 1;
        t = a;
        b = (s32)randomNext() % n + 1;
        t -= *(f32 *)0x2144F4;
        out.x = gCamera.pos.x - gBody->pos.x + t;
        { f32 bf; bf = (f32)b - *(f32 *)0x2144F4; out.y = (gCamera.pos.y - gBody->pos.y) + bf; }
        out.z = gCamera.pos.z - gBody->pos.z - t;
    } else {
        transformVector(0.0f, 0.0f, -200.0f, &out, gBody->rot);
    } } while (0); } while (0);
    spawn_effect_at(&off, &out, D_217B6C, 0, 1, gActor[0x40]);
    turn_body_yaw(*(f32 *)0x2144F8);
}

