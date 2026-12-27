#include "common_code_80255E40.h"

typedef struct { f32 x, y, z; } Vec178;
typedef struct { u8 pad0[0x18]; f32 rot; u8 pad1C[8]; Vec178 pos; } Part178;
typedef struct {
    u8 pad0[4];
    s32 type;
    u8 pad8[0xC];
    Part178 *unk14;
    Part178 *unk18;
    Part178 *unk1C;
    Part178 *unk20;
    u8 pad24[0x20];
    f32 phase;
    f32 speed;
} Obj178;
f64 sqrt(f64);
f64 func_8011B5E0(f64);
f64 func_8011B910(f64);
f64 func_8011BDB0(f64);
u32 func_80113AD0(void);
s32 func_80109318(s32, Vec178 *, s32);
void func_802A1140(Vec178 *, Vec178 *, f32, f32, f32, s32, f32, s32, s32, s32, s32);
extern const Vec178 D_2035C8;
extern f32 D_80074BC0;

void func_80256178(Obj178 *obj) {
    Part178 *part;
    f32 ang;
    f32 c;
    f32 s;
    f32 d;
    f32 rot;
    Vec178 pos;
    Vec178 vel;
    Vec178 pos2;

    part = obj->unk1C;
    part->rot = func_8011BDB0(obj->phase) * 30.0;
    ang = part->rot * 0.017453294f;
    c = func_8011B910(ang) * 728.0;
    s = func_8011BDB0(ang) * -728.0;
    d = 728.0f;
    d -= c;
    rot = func_8011B5E0(d * 0.000921659f) * -57.29577791868204;
    obj->unk18->rot = rot;
    obj->unk18->pos.y = obj->unk1C->pos.y + s - (f32) sqrt(1177225.0f - (d *= d));
    c = func_8011B910(ang) * 1016.0;
    s = func_8011BDB0(ang) * 1016.0;
    obj->unk20->rot = obj->type >= 2 ? func_8011B5E0((843.0f - c) * 0.0010266941f) * -57.29577791868204
                                     : func_8011B5E0((843.0f - c) * 0.0010266941f) * 57.29577791868204;
    c = 1016.0f - c;
    d = -(f32) sqrt(948676.0f - c * c);
    obj->unk20->pos.y = obj->unk1C->pos.y + s + d;
    obj->unk14->pos.y = obj->unk20->pos.y - 663.0f;
    {
        s32 r;
        s32 r2;
        vel = D_2035C8;
        r = func_80113AD0();
        if (obj->phase > 1.5707964f && obj->phase < 4.712389f) {
            if (r & 1) {
                pos.x = obj->unk14->pos.x + 128.0f;
                vel.x = 5.0f;
            } else {
                pos.x = obj->unk14->pos.x - 128.0f;
                vel.x = -5.0f;
            }
            pos.y = 640.0f;
            pos.z = obj->unk14->pos.z + (r & 0x1FF) - 256.0f;
            func_802A1140(&pos, &vel, 0.98f, 16.0f, 60.0f, 0x1C, (s32) func_80113AD0() % 3, 0xFF, 0xFF, 0xFF, 2);
        } else if (r & 0x400) {
            vel.z = obj->type >= 2 ? 8.0f : -8.0f;
            pos.x = (r & 0x7F) + obj->unk18->pos.x - 64.0f;
            pos.y = 1792.0f;
            r2 = func_80113AD0() & 0x7F;
            pos.z = obj->type >= 2 ? r2 - 0x81A : r2 + 0x4E7;
            func_802A1140(&pos, &vel, 0.98f, 16.0f, 60.0f, 0x1C, (s32) func_80113AD0() % 3, 0xFF, 0xFF, 0xFF, 2);
        }
        if (obj->phase > 3.1415927f && obj->phase - obj->speed * D_80074BC0 < 3.1415927f) {
            pos.x = obj->unk14->pos.x;
            pos.y = 640.0f;
            pos.z = obj->unk14->pos.z;
            func_80109318(0x190, &pos, 0);
        }
    }
    if (obj->phase - obj->speed * D_80074BC0 < 0.0f) {
        pos2.x = obj->unk18->pos.x;
        pos2.y = 1792.0f;
        pos2.z = obj->type >= 2 ? -2010.0f : 1319.0f;
        func_80109318(0x190, &pos2, 0);
    }
    if (obj->phase > 4.712389f && obj->phase - obj->speed * D_80074BC0 < 4.712389f) {
        func_80109318(0x1A3, &obj->unk20->pos, 0);
    }
}
