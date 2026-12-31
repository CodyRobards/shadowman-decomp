u32 random_next(void);
f32 random_offset(f32);
f32 random_scaled(f32);
void spawn_typed_particle(f32 *, f32 *, f32, f32, f32, s32, f32, s32);
void finish_expired_effect(void *);
void update_effect(void *);
extern f32 gEffectDelta;
typedef struct { f32 x, y, z; } Vec3_ACB44;
typedef struct {
  u8 pad_0[0x2C];
  f32 lifeTotal;
  f32 lifeRemaining;
  u8 pad_34[0x1C];
  u8 flags;
  s8 state;
  u8 pad_52[2];
  Vec3_ACB44 pos;
} Obj_ACB44;

/**
 * Per-frame update for a particle-burst effect (same record layout as
 * draw_fading_effect_copies). Counts lifeRemaining down; in state 0 it
 * runs the common effect update (unless flag bit 4 is set) and spawns
 * three typed particles per frame at jittered positions around pos.
 * On expiry, flag bit 4 restarts it with a random 128..255 life and
 * state 1, otherwise the effect finishes.
 */
void update_particle_burst_effect(Obj_ACB44 *effect)
{
  f32 spawnPos[3];
  f32 spawnVel[3];
  f32 particleSize;
  f32 posSpreadXZ;
  f32 burstSpread;
  f32 velSpread;
  u32 i;

  effect->lifeRemaining -= gEffectDelta;
  if (effect->lifeRemaining <= 0.0f) {
    effect->lifeRemaining = 0.0f;
  }
  if (effect->state == 0) {
    if (!(effect->flags & 4)) {
      update_effect(effect);
    }
    i = 0;
    posSpreadXZ = *(f32 *)0x216628;
    burstSpread = *(f32 *)0x21662C;
    velSpread = *(f32 *)0x216630;
    for (; i < 3; i++) {
      *(Vec3_ACB44 *)spawnPos = effect->pos;
      spawnPos[0] += random_offset(posSpreadXZ);
      spawnPos[2] += random_offset(posSpreadXZ);
      spawnPos[1] += random_scaled(burstSpread);
      spawnVel[0] = random_offset(velSpread);
      spawnVel[1] = random_offset(velSpread);
      spawnVel[2] = random_offset(velSpread);
      particleSize = random_scaled(burstSpread) + burstSpread;
      spawn_typed_particle(spawnPos, spawnVel, 0.98f, particleSize, *(f32 *)0x216634, 4, (f32)(((s32)random_next() % 7) + 1), 2);
    }
    if (effect->lifeRemaining <= 0.0f && (effect->flags & 4)) {
      f32 newLife = (f32)(((s32)random_next() % 128) + 0x80);
      effect->lifeTotal = newLife;
      effect->lifeRemaining = newLife;
      effect->state++;
      return;
    }
    if (effect->lifeRemaining <= 0.0f) {
      finish_expired_effect(effect);
    }
  } else if (effect->lifeRemaining <= 0.0f) {
    finish_expired_effect(effect);
  }
}
