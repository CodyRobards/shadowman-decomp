f32 math_cos(f32);
s32 randomNext(void);
f32 math_sin(f32);
s32 queue_sprite(s32, s32, s16, s16, s32, s32, s32 *, s32, s32, s32, s32, s32, s32, s32);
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
Particle *spawn_particle(Vec3 *, s32, s32 *);
extern s16 gScreenWidth;
extern s16 gScreenHeight;
extern s32 D_80036AF8;
extern s32 D_80036D48;
extern s32 D_80036D50;
typedef struct { u8 pad[0x24]; Vec3 pos; } CameraOrigin;
extern CameraOrigin gCamera;
typedef struct { u8 pad[0x14]; f32 dt; u8 pad18[8]; u8 active; } EffectState;
extern EffectState gEffectState;
typedef struct { Vec3 pos; u8 padC[0x1C]; f32 f28; u8 pad2C[0x28]; f32 f54; } Effect;

/**
 * Per-frame update for a ring effect: it keeps the effect anchored to the camera, emits two particles
 * on opposite sides of an expanding circle plus one random puff, ticks the effect's lifetime down, and
 * from the remaining lifetime drives the global effect state's active flag and the alpha of a
 * full-screen white overlay.
 */
void update_ring_effect(Effect *arg0)
{
  Vec3 pos;
  Particle *p;
  f32 radius;
  f32 t;
  u32 i;
  s32 alpha;
  CameraOrigin *origin;
  f32 v;

  arg0->pos = gCamera.pos;
  if (arg0->f54 >= 50.0f) radius = (100.0f - arg0->f54) * 2.0f + 32.0f;
  else radius = arg0->f54 * 2.0f + 32.0f;
  pos.y = gCamera.pos.y - 150.0f;
  for (i = 0; i < 2; i++) {
    pos.x = gCamera.pos.x + math_sin((arg0->f28 + (f32) (i * 180)) * 0.017453294f) * radius;
    pos.z = gCamera.pos.z + -math_cos((arg0->f28 + (f32) (i * 180)) * 0.017453294f) * radius;
    p = spawn_particle(&pos, 0, &D_80036D48);
    if (p != NULL) {
      p->f54 = p->f50 = 70.0f;
      p->rot.x = p->rot.z = 0.0f;
      p->vel.y = 4.0f;
      p->rot.y = randomNext() % 360;
      p->flags |= 8;
      p->f4C = 2.0f;
    }
  }
  origin = &gCamera;
  pos.x = origin->pos.x + math_sin((f32) (randomNext() % 360) * 0.017453294f) * 200.0f;
  pos.z = origin->pos.z + -math_cos((f32) (randomNext() % 360) * 0.017453294f) * 200.0f;
  p = spawn_particle(&pos, 0, &D_80036D50);
  if (p != NULL) {
    p->vel.y = 0.0f;
    v = p->vel.y;
    p->f54 = p->f50 = 30.0f;
    p->rot.x = p->rot.z = v;
    p->rot.y = randomNext() % 360;
    p->spin.y = v;
    p->flags |= 8;
    p->f4C = 2.0f;
  }
  arg0->f28 += 8.0f;
  t = arg0->f54;
  arg0->f54 = t - gEffectState.dt;
  if (arg0->f54 <= 0.0f) arg0->f54 = 0.0f;
  if (t >= 90.0f) {
    t = 10.0f - (t - 90.0f);
    if (arg0->f54 < 90.0f) gEffectState.active = 1;
  } else if (t >= 80.0f) {
    t = t - 80.0f;
  } else if (t >= 20.0f) {
    return;
  } else if (t >= 10.0f) {
    t = 10.0f - (t - 10.0f);
    if (arg0->f54 < 10.0f) gEffectState.active = 0;
  }
  alpha = t * 25.5f;
  if (((u8 *) &alpha)[3]) {
    queue_sprite(0, 0, gScreenWidth, gScreenHeight, 2, 2, &D_80036AF8, 0, 0, 3, 0xFF, 0xFF, 0xFF, ((u8 *) &alpha)[3]);
  }
}
