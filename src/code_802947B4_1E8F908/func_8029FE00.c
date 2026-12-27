#include "common.h"

extern struct { f32 a; f32 b; } D_8007DB88;
extern f32 D_8002D200;
extern f32 D_8002D204;
f32 func_801132A0(f32);
f32 func_80113BE0(f32);
void func_8021F8CC(f32, f32, f32, f32, f32, f32, s16, s16, s32, s32, u16, u16, u8, u8, u8, u8);
f32 func_8022EBE8(f32);
f32 func_8022EC3C(f32);
typedef struct { u8 pad0[4]; u8 w; u8 h; u8 pad6[6]; s32 data; } Tex_9FE00;
Tex_9FE00 *func_80296738(s32);
extern Tex_9FE00 *D_8002C1B0;
extern s32 D_8005276C;
typedef struct { f32 x, y; u8 pad8[4]; f32 cx, cy; u8 pad14[0x3C]; f32 total; f32 left; u8 pad58[0x14]; s32 tex; } Obj_9FE00;

void func_8029FE00(Obj_9FE00 *o)
{
  u32 alpha;
  f32 t, r, x, y, sx, sy, dx, dy;

  o->x = o->cx + func_8022EBE8(4.5f);
  o->y = o->cy + func_8022EBE8(4.5f);
  o->left -= D_8007DB88.b;
  if (o->left <= 0.0f) {
    o->left = 0.0f;
  }
  D_8002C1B0 = func_80296738(o->tex);
  if (D_8002C1B0 != NULL) {
    t = o->left;
    if (t > 100.0f) {
      t -= 100.0f;
      alpha = 80.0f - t * 0.79999995f;
    } else {
      alpha = t * 0.79999995f;
    }
    r = o->left / o->total * 16.0f;
    x = o->x - func_80113BE0((f32)(D_8005276C * 4) * 0.017453294f) * r;
    y = o->y + func_801132A0((f32)(D_8005276C * 4) * 0.017453294f) * r;
    sx = D_8002D200 + (f32)(0xA0 / D_8002C1B0->w);
    sy = D_8002D204 + (f32)(0xA0 / D_8002C1B0->h);
    func_8021F8CC(x - (f32)(D_8002C1B0->w >> 1), y - (f32)(D_8002C1B0->h >> 1), x, y, sx, sy, D_8002C1B0->w, D_8002C1B0->h, D_8002C1B0->data, 0, 0, 3, 0xFF, 0xFF, 0xFF, alpha);
    if (o->left < 200.0f) {
      dx = func_8022EC3C(0.0625f);
      dy = func_8022EC3C(0.083333336f);
    } else {
      dx = dy = 0.0f;
    }
    func_8021F8CC(x - (f32)(D_8002C1B0->w >> 1), y - (f32)(D_8002C1B0->h >> 1), x, y, sx + dx, sy + dy, D_8002C1B0->w, D_8002C1B0->h, D_8002C1B0->data, 0, 0, 3, 0xFF, 0xFF, 0xFF, 0x14);
  }
}
