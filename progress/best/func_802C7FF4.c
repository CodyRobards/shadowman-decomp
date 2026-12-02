typedef struct { f32 x, y, z; } Vec3;
typedef struct { u8 pad0[0x24]; Vec3 pos; } Obj;
extern char D_80075598[];
extern s32 D_8006A5B4;
extern f32 func_802401D0(Vec3 *, Vec3 *, f32);

s32 func_802C7FF4(void) {
    Vec3 in;
    Vec3 out;
    Vec3 p;
    Vec3 *pi = &in;
    f32 (*m)[3] = (f32 (*)[3])(D_80075598 + 4);
    Obj *o;
    f32 c, zero;

    in.x = 0.0f;
    in.y = *(f32 *)0x21856C;
    in.z = *(f32 *)0x218570;
    out.y = pi->y * m[1][1] + pi->z * m[1][2];
    out.z = pi->y * m[2][1] + pi->z * m[2][2];
    out.x = pi->x * 0 + pi->y * m[0][1] + pi->z * m[0][2];
    c = *(f32 *)0x218574;
    zero = pi->x;
    o = (Obj *)((char *)m - 0x34);
    D_8006A5B4 = 3;
    p.x = o->pos.x;
    p.z = o->pos.z;
    out.x += p.x;
    p.y = (out.y += o->pos.y);
    out.z += p.z;
    if (func_802401D0((Vec3 *)((char *)m - 0x10), &p, c) != zero) {
        return 0;
    }
    if (func_802401D0(&p, &out, c) == zero) {
        return 1;
    }
    return 0;
}
