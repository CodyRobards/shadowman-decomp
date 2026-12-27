#include "common.h"

typedef struct { f32 x, y, z; } Vec3f;
typedef struct { s16 x, y, z; u16 flag; s16 s, t; u32 color; } Vtx;
typedef struct { s32 pad; u32 count; Vec3f points[10]; } Trail;
typedef struct { s32 image; u8 width; u8 height; } Texture;
typedef struct {
    Vec3f pos;
    Vec3f target;
    Vec3f vel;
    u8 pad24[0x20];
    Trail *trail;
    u8 pad48[8];
    f32 unk50;
    f32 life;
} Spark;
typedef struct { u8 pad0[0x14]; f32 dt; } GameState;
void *func_8021E37C(s32);
void func_8021E990(f32, f32, f32, f32, f32, f32, s32, s32, s32, s32, Texture *);
s32 func_80222D10(void *, u32, s32, void *, void *);
f32 func_8022EBE8(f32);
f32 func_8022EC3C(f32);
f32 func_8025D960(Vec3f *);
s32 func_80296738(s32);
void func_8029B6C4(Vec3f *, Vec3f *);
extern Texture *D_8002C1B0;
extern Vec3f *D_8005EA2C;
extern GameState D_8007DB78;

void func_80298AF4(Spark *arg0) {
    Vec3f delta;
    Vec3f pos;
    Vec3f vel;
    Vec3f p0;
    Vec3f p1;
    Trail *trail = arg0->trail;
    Vtx *verts;
    s32 count;
    s32 i;
    Texture *tex;

    delta.x = arg0->target.x - arg0->pos.x;
    delta.y = arg0->target.y - arg0->pos.y;
    delta.z = arg0->target.z - arg0->pos.z;
    if (sqrtf(delta.x * delta.x + delta.y * delta.y + delta.z * delta.z) >= 8.0f) {
        func_8025D960(&delta);
        arg0->vel.x = delta.x * 8.0f;
        arg0->vel.y = delta.y * 8.0f;
        arg0->vel.z = delta.z * 8.0f;
    } else {
        arg0->life = arg0->unk50 = 0.0f;
        arg0->vel.x = arg0->target.x - arg0->pos.x;
        arg0->vel.y = arg0->target.y - arg0->pos.y;
        arg0->vel.z = arg0->target.z - arg0->pos.z;
    }
    arg0->pos.x += arg0->vel.x * D_8007DB78.dt;
    arg0->pos.y += arg0->vel.y * D_8007DB78.dt;
    arg0->pos.z += arg0->vel.z * D_8007DB78.dt;
    for (i = 2; i != 0; i--) {
        vel.x = arg0->vel.x * func_8022EC3C(2.0f) * -0.25f;
        vel.y = arg0->vel.y * func_8022EC3C(2.0f) * -0.25f;
        vel.z = arg0->vel.z * func_8022EC3C(2.0f) * -0.25f;
        pos.x = arg0->pos.x + func_8022EBE8(3.0f);
        pos.y = arg0->pos.y + func_8022EBE8(3.0f);
        pos.z = arg0->pos.z + func_8022EBE8(3.0f);
        func_8029B6C4(&pos, &vel);
    }
    arg0->life -= D_8007DB78.dt;
    if (arg0->life <= 0.0f) {
        arg0->life = 0.0f;
    }
    tex = (Texture *)func_80296738(0x17);
    D_8002C1B0 = tex;
    if (tex != NULL) {
        func_8021E990(arg0->pos.x, arg0->pos.y, arg0->pos.z, 2.0f, 2.0f, 8.0f, 0xFF, 0xFF, 0xFF, 0xFF, tex);
    }
    if (trail != NULL) {
        trail->count++;
        if (trail->count >= 10) {
            trail->count = 10;
        }
        for (i = trail->count - 1; i > 0; i--) {
            trail->points[i].x = trail->points[i - 1].x + func_8022EBE8(8.0f);
            trail->points[i].y = trail->points[i - 1].y + func_8022EBE8(8.0f);
            trail->points[i].z = trail->points[i - 1].z + func_8022EBE8(8.0f);
        }
        trail->points[0] = arg0->pos;
        if (trail->count >= 2) {
            D_8002C1B0 = (Texture *)func_80296738(0x18);
            if (D_8002C1B0 != NULL) {
                verts = func_8021E37C((trail->count - 1) * 4);
                if (verts != NULL) {
                    p0 = p1 = trail->points[0];
                    p0.x += 20.0f;
                    p0.y += 20.0f;
                    p0.z += 20.0f;
                    p1.x -= 20.0f;
                    p1.y -= 20.0f;
                    p1.z -= 20.0f;
                    count = 0;
                    for (i = 1; i < trail->count; i++, count += 4) {
                        verts[count].x = p0.x - D_8005EA2C->x;
                        verts[count].y = p0.y - D_8005EA2C->y;
                        verts[count].z = p0.z - D_8005EA2C->z;
                        verts[count + 1].x = p1.x - D_8005EA2C->x;
                        verts[count + 1].y = p1.y - D_8005EA2C->y;
                        verts[count + 1].z = p1.z - D_8005EA2C->z;
                        p0 = p1 = trail->points[i];
                        p0.x += 20.0f;
                        p0.y += 20.0f;
                        p0.z += 20.0f;
                        p1.x -= 20.0f;
                        p1.y -= 20.0f;
                        p1.z -= 20.0f;
                        verts[count + 2].x = p1.x - D_8005EA2C->x;
                        verts[count + 2].y = p1.y - D_8005EA2C->y;
                        verts[count + 2].z = p1.z - D_8005EA2C->z;
                        verts[count + 3].x = p0.x - D_8005EA2C->x;
                        verts[count + 3].y = p0.y - D_8005EA2C->y;
                        verts[count + 3].z = p0.z - D_8005EA2C->z;
                    }
                    for (i = 0; i < count; i += 4) {
                        verts[i].flag = 0;
                        verts[i].s = 0;
                        verts[i].t = 0;
                        verts[i].color = 0xE39693FF;
                        verts[i + 1].flag = 0;
                        verts[i + 1].s = (s32)(f32)D_8002C1B0->width << 6;
                        verts[i + 1].t = 0;
                        verts[i + 1].color = 0xE39693FF;
                        verts[i + 2].flag = 0;
                        verts[i + 2].s = (s32)(f32)D_8002C1B0->width << 6;
                        verts[i + 2].t = (s32)(f32)D_8002C1B0->height << 6;
                        verts[i + 2].color = 0xE39693FF;
                        verts[i + 3].flag = 0;
                        verts[i + 3].s = 0;
                        verts[i + 3].t = (s32)(f32)D_8002C1B0->height << 6;
                        verts[i + 3].color = 0xE39693FF;
                    }
                    func_80222D10(verts, count, 4, D_8002C1B0, NULL);
                }
            }
        }
    }
}
