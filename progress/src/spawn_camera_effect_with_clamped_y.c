typedef struct {
  u8 pad0[0x1C];
  f32 height;
  u8 pad20[4];
  EffectVec pos;
  u8 pad30[4];
  f32 mtx[0x24];
} EffectSpawnBody;
typedef struct {
  u8 pad0[0x24];
  EffectVec pos;
} EffectSpawnCamera;
typedef struct {
  u8 pad0[0x40];
  u8 effectEntryId;
} EffectSpawnActor;
u32 random_next(void);
void transform_vector(f32, f32, f32, EffectVec *, void *);
f32 clamp_f32_symmetric(f32);
unsigned int spawn_effect_at(EffectVec *, EffectVec *, u8 *, s32, s32, s32);
extern EffectSpawnBody *gBody;
extern EffectSpawnCamera gCamera;
extern EffectSpawnActor *gActor;
extern u8 D_00217C0C[];
inline static s32 randomBelowPlusOne(s32 n)
{
  return ((s32) random_next()) % n + 1;
}

inline static f32 clampVelocityY(f32 value)
{
  return clamp_f32_symmetric(value);
}

/**
 * Spawns one effect at the current body, directed toward the camera.
 *
 * The spawn position is the body position plus the offset obtained by
 * running (constant at 0x214F84, the local offset's x cast as in the
 * matched code, 90) through the body's 3x3 matrix at +0x34. The
 * velocity runs from the body position to the camera position with
 * independent random jitter (1..60, centred by the constant at
 * 0x214F8C) added to x and y and subtracted from z; the y velocity is
 * then clamped symmetrically. The effect is spawned from definition
 * D_00217C0C with entry id taken from the current actor at +0x40.
 * The absolute-address float constants and the casts in the transform
 * call are load-bearing for the byte match and must stay as written.
 */
void spawn_camera_effect_with_clamped_y(void)
{
  EffectVec spawnPos;
  EffectVec localOffset;
  EffectVec velocity;
  f32 jitterX;
  s32 jitterY;
  f32 jitterYCentered;
  localOffset.x = 0.0f;
  localOffset.y = gBody->height - (*((f32 *) 0x214F88));
  localOffset.z = 0.0f;
  transform_vector(*((f32 *) 0x214F84), (short) ((unsigned int) localOffset.x), 90.0f, &spawnPos, (*gBody).mtx);
  spawnPos.x += gBody->pos.x;
  spawnPos.y += gBody->pos.y;
  spawnPos.z += gBody->pos.z;
  jitterX = randomBelowPlusOne(60);
  jitterY = randomBelowPlusOne(60);
  jitterX -= *((f32 *) 0x214F8C);
  velocity.x = (gCamera.pos.x - gBody->pos.x) + jitterX;
  jitterYCentered = jitterY - (*((f32 *) 0x214F8C));
  velocity.y = (gCamera.pos.y - gBody->pos.y) + jitterYCentered;
  velocity.z = (gCamera.pos.z - gBody->pos.z) - jitterX;
  velocity.y = clampVelocityY(velocity.y);
  spawn_effect_at(&spawnPos, &velocity, D_00217C0C, 0, 1, gActor->effectEntryId);
}
