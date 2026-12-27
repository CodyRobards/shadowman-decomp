#include "common.h"

f32 func_801132A0(f32);
s32 func_80113AD0(void);
f32 func_80113BE0(f32);
s32 func_8021FB8C(s32, s32, s16, s16, s32, s32, s32 *, s32, s32, s32, s32, s32, s32, s32);
typedef struct { f32 x, y, z; } Vec3;
typedef struct {
  u8 pad0[0x18];
  Vec3 vel;
  Vec3 rot;
  Vec3 spin;
  u8 pad3C[0x10];
  f32 f4C;
  f32 f50;
  f32 f54;
  u8 pad58[0x1A];
  u8 flags;
} Particle;
Particle *func_80296BC0(Vec3 *, s32, s32 *);
extern s16 D_8002C110;
extern s16 D_8002C112;
extern s32 D_80036AF8;
extern s32 D_80036D48;
extern s32 D_80036D50;
typedef struct { u8 pad[0x24]; Vec3 pos; } CameraOrigin;
extern CameraOrigin D_80075568;
typedef struct { u8 pad[0x14]; f32 dt; u8 pad18[8]; u8 active; } EffectState;
extern EffectState D_8007DB78;
typedef struct { Vec3 pos; u8 padC[0x1C]; f32 f28; u8 pad2C[0x28]; f32 f54; } Effect;

void func_8029A778(Effect *arg0)
{
  Vec3 pos;
  Particle *p;
  f32 radius;
  f32 t;
  u32 i;
  s32 alpha;
  CameraOrigin *origin;
  f32 v;

  arg0->pos = D_80075568.pos;
  if (arg0->f54 >= 50.0f) radius = (100.0f - arg0->f54) * 2.0f + 32.0f;
  else radius = arg0->f54 * 2.0f + 32.0f;
  pos.y = D_80075568.pos.y - 150.0f;
  for (i = 0; i < 2; i++) {
    pos.x = D_80075568.pos.x + func_80113BE0((arg0->f28 + (f32) (i * 180)) * 0.017453294f) * radius;
    pos.z = D_80075568.pos.z + -func_801132A0((arg0->f28 + (f32) (i * 180)) * 0.017453294f) * radius;
    p = func_80296BC0(&pos, 0, &D_80036D48);
    if (p != NULL) {
      p->f54 = p->f50 = 70.0f;
      p->rot.x = p->rot.z = 0.0f;
      p->vel.y = 4.0f;
      p->rot.y = func_80113AD0() % 360;
      p->flags |= 8;
      p->f4C = 2.0f;
    }
  }
  origin = &D_80075568;
  pos.x = origin->pos.x + func_80113BE0((f32) (func_80113AD0() % 360) * 0.017453294f) * 200.0f;
  pos.z = origin->pos.z + -func_801132A0((f32) (func_80113AD0() % 360) * 0.017453294f) * 200.0f;
  p = func_80296BC0(&pos, 0, &D_80036D50);
  if (p != NULL) {
    p->vel.y = 0.0f;
    v = p->vel.y;
    p->f54 = p->f50 = 30.0f;
    p->rot.x = p->rot.z = v;
    p->rot.y = func_80113AD0() % 360;
    p->spin.y = v;
    p->flags |= 8;
    p->f4C = 2.0f;
  }
  arg0->f28 += 8.0f;
  t = arg0->f54;
  arg0->f54 = t - D_8007DB78.dt;
  if (arg0->f54 <= 0.0f) arg0->f54 = 0.0f;
  if (t >= 90.0f) {
    t = 10.0f - (t - 90.0f);
    if (arg0->f54 < 90.0f) D_8007DB78.active = 1;
  } else if (t >= 80.0f) {
    t = t - 80.0f;
  } else if (t >= 20.0f) {
    return;
  } else if (t >= 10.0f) {
    t = 10.0f - (t - 10.0f);
    if (arg0->f54 < 10.0f) D_8007DB78.active = 0;
  }
  alpha = t * 25.5f;
  if (((u8 *) &alpha)[3]) {
    func_8021FB8C(0, 0, D_8002C110, D_8002C112, 2, 2, &D_80036AF8, 0, 0, 3, 0xFF, 0xFF, 0xFF, ((u8 *) &alpha)[3]);
  }
}
