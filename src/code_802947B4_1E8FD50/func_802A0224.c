#include "common.h"

typedef struct { u8 r, g, b, a; } Color;
typedef struct { f32 x, y, z; } Vec;
typedef struct {
    f32 x, y, z;
    f32 baseX, baseY, baseZ;
    u8 pad18[0x38];
    f32 duration;
    f32 time;
    u8 pad58[0x14];
    s32 texture;
} Overlay;
f32 func_80113BE0(f32);
f64 func_8011B910(f64);
f32 func_8022EBE8(f32);
f32 func_8022EC3C(f32);
void func_8022EF10(f32, f32, f32, f32, s32, s32, Color *);
s32 func_80296738(s32);
extern s32 D_8002C1B0;
extern f32 D_8002D200;
extern f32 D_8002D204;
extern s32 D_8005276C;
extern Color D_8007BB00[4];
extern f32 D_8007DB88[2];

void func_802A0224(Overlay *o) {
    f32 a, w, h, radius, dx, dy, x, y;
    u8 alpha;

    o->x = o->baseX + func_8022EBE8(4.5f);
    o->y = o->baseY + func_8022EBE8(4.5f);
    o->time -= D_8007DB88[1];
    if (o->time <= 0.0f) {
        o->time = 0.0f;
    }
    D_8002C1B0 = func_80296738(o->texture);
    if (D_8002C1B0) {
        w = D_8002D200 * 160.0f;
        h = D_8002D204 * 160.0f;
        if (o->time < 100.0f) {
            alpha = o->time * 0.79999995f;
        } else if (o->duration - o->time < 100.0f) {
            alpha = (o->duration - o->time) * 0.79999995f;
        } else {
            alpha = 80;
        }
        radius = o->time / o->duration * 16.0f;
        D_8007BB00[0].a = D_8007BB00[1].a = D_8007BB00[2].a = D_8007BB00[3].a = alpha;
        { f32 x; f64 y2;
        a = D_8005276C * 4;
        a *= 0.017453294f;
        x = o->x - func_80113BE0(a) * radius;
        y2 = o->y;
        a = D_8005276C * 4;
        a *= 0.017453294f;
        y2 = y2 + func_8011B910(a) * radius;
        func_8022EF10(x, y2, w, h, 0, 0x86, D_8007BB00); }
        D_8007BB00[0].a = D_8007BB00[1].a = D_8007BB00[2].a = D_8007BB00[3].a = 20;
        if (o->time < o->duration) {
            dx = func_8022EC3C(20.0f);
            dy = func_8022EC3C(20.0f);
        } else {
            dx = dy = 0.0f;
        }
        { f32 x; f64 y2;
        a = D_8005276C * 4;
        a *= 0.017453294f;
        x = o->x + func_80113BE0(a) * radius;
        y2 = o->y;
        a = D_8005276C * 4;
        a *= 0.017453294f;
        y2 = y2 - func_8011B910(a) * radius;
        func_8022EF10(x, y2, w + dx, h + dy, 0, 6, D_8007BB00); }
    }
}
