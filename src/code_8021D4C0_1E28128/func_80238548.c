#include "decompdecomp_sync_bb8914b4f8c379155ec2.h"
#line 1 "func.c"
typedef struct { f32 x, y, z; } Vec;
typedef struct { s16 x, y, z; } SVec;
typedef struct { s16 id; Vec pos; f32 radius; f32 radiusSq; f32 intensity; u8 r, g, b; u8 pad[0x5C - 0x1F]; } Light;
typedef struct { Vec dir; f32 r, g, b, intensity; } LightOut;
typedef struct { u8 p0[0x34]; f32 mtx[4][3]; u8 *data; } Obj;
extern u32 D_8006973C;
extern LightOut D_80069758[];
extern u8 D_80069848[];
extern s32 D_8006989C;
extern Light *D_800698A0;
void func_80239FCC(Vec *, LightOut *, u8 *);

void func_80238548(Obj *obj) {
    Vec diff;
    Vec pos;
    Light *light;
    LightOut *out;
    u32 i;

    u8 *data = obj->data;
    SVec *in = (SVec *)(data + 0xC);
    f32 (*m)[3] = obj->mtx;
    f32 x = *(s16 *)(data + 0xC);
    f32 x0 = x * obj->mtx[0][0];
    f32 y = in->y;
    f32 y0 = y * m[0][1];
    f32 y1 = y * m[1][1];
    f32 z = in->z;
    f32 z1 = z * m[1][2];
    f32 x1 = x * m[1][0];
    f32 oy = (x1 + y1 + z1) + m[3][1];
    f32 z0 = z * m[0][2];
    f32 tx = m[3][0];
    f32 x2, y2, z2;
    f32 ox, oz;

    pos.y = oy;
    x2 = x * m[2][0];
    y2 = y * m[2][1];
    z2 = z * m[2][2];
    ox = x0 + y0 + z0 + tx;
    out = D_80069758;
    light = D_800698A0;
    oz = x2 + y2 + z2 + m[3][2];
    i = 0;
    pos.x = ox;
    pos.z = oz;
    if (i < D_8006973C) {
        
        for (; i < D_8006973C; i++) {
            s32 n = D_8006989C;
            f32 one = 1.0f;
            if (n < 8) {
                if (light->id != -1) {
                    f32 distSq;
                    diff.x = pos.x - light->pos.x;
                    diff.y = pos.y - light->pos.y;
                    diff.z = pos.z - light->pos.z;
                    distSq = diff.x * diff.x + diff.y * diff.y + diff.z * diff.z;
                    if (distSq < light->radiusSq) {
                        f32 scale;
                        f32 t;
                        distSq = __builtin_sqrtf(distSq);
                        if (distSq == 0.0f) {
                            distSq = *(const f32 *)0x202474;
                        }
                        scale = one / distSq;
                        diff.x *= scale;
                        diff.y *= scale;
                        diff.z *= scale;
                        func_80239FCC(&diff, out, D_80069848);
                        t = one - distSq / light->radius;
                        out->r = light->r;
                        out->g = light->g;
                        out->b = light->b;
                        out->intensity = t * t * light->intensity;
                        D_8006989C++;
                        out++;
                    }
                }
                light++;
            }
        }
    }
}




