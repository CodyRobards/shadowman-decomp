f32 math_cos(f32);
s32 random_next(void);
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
void update_ring_effect(Effect *effect)
{
  Vec3 pos;
  Particle *particle;
  f32 radius;
  f32 life;
  u32 i;
  s32 alpha;
  CameraOrigin *cam;
  f32 zero;

  effect->pos = gCamera.pos;
  if (effect->f54 >= 50.0f) radius = (100.0f - effect->f54) * 2.0f + 32.0f;
  else radius = effect->f54 * 2.0f + 32.0f;
  pos.y = gCamera.pos.y - 150.0f;
  for (i = 0; i < 2; i++) {
    pos.x = gCamera.pos.x + math_sin((effect->f28 + (f32) (i * 180)) * 0.017453294f) * radius;
    pos.z = gCamera.pos.z + -math_cos((effect->f28 + (f32) (i * 180)) * 0.017453294f) * radius;
    particle = spawn_particle(&pos, 0, &D_80036D48);
    if (particle != NULL) {
      particle->f54 = particle->f50 = 70.0f;
      particle->rot.x = particle->rot.z = 0.0f;
      particle->vel.y = 4.0f;
      particle->rot.y = random_next() % 360;
      particle->flags |= 8;
      particle->f4C = 2.0f;
    }
  }
  cam = &gCamera;
  pos.x = cam->pos.x + math_sin((f32) (random_next() % 360) * 0.017453294f) * 200.0f;
  pos.z = cam->pos.z + -math_cos((f32) (random_next() % 360) * 0.017453294f) * 200.0f;
  particle = spawn_particle(&pos, 0, &D_80036D50);
  if (particle != NULL) {
    particle->vel.y = 0.0f;
    zero = particle->vel.y;
    particle->f54 = particle->f50 = 30.0f;
    particle->rot.x = particle->rot.z = zero;
    particle->rot.y = random_next() % 360;
    particle->spin.y = zero;
    particle->flags |= 8;
    particle->f4C = 2.0f;
  }
  effect->f28 += 8.0f;
  life = effect->f54;
  effect->f54 = life - gEffectState.dt;
  if (effect->f54 <= 0.0f) effect->f54 = 0.0f;
  if (life >= 90.0f) {
    life = 10.0f - (life - 90.0f);
    if (effect->f54 < 90.0f) gEffectState.active = 1;
  } else if (life >= 80.0f) {
    life = life - 80.0f;
  } else if (life >= 20.0f) {
    return;
  } else if (life >= 10.0f) {
    life = 10.0f - (life - 10.0f);
    if (effect->f54 < 10.0f) gEffectState.active = 0;
  }
  alpha = life * 25.5f;
  if (((u8 *) &alpha)[3]) {
    queue_sprite(0, 0, gScreenWidth, gScreenHeight, 2, 2, &D_80036AF8, 0, 0, 3, 0xFF, 0xFF, 0xFF, ((u8 *) &alpha)[3]);
  }
}
