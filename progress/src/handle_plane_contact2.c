f32 func_8011B7E0(f32, f32);
f32 random_offset(f32);
f32 random_scaled(f32);
void build_euler_matrix(f32 *, f32 (*)[3]);
s32 spawn_effect(s32, f32 *, s32 *, f32, f32, s32);
s32 spawn_scaled_particle(f32 *, s32 *, f32, f32);
s32 run_contact_callback(void *, void *);
s32 play_contact_sound(void *);
s32 lookup_effect_kind(u8);
s32 record_contact_hit(void *, void *, void *);
extern s32 gParticleVelBase;
typedef struct { f32 x, y, z; } Vec3;
extern Vec3 gEffectContactPos;
extern Vec3 gLevelOrigin;
typedef struct { u8 pad[0x80]; Vec3 pos; } SweepState_t;
extern SweepState_t gSweepState;
typedef struct {
  u8 pad_00[0x30];
  s32 state;
  u8 pad_34[0x1C];
  u8 flags;
} EffectInstance;

/**
 * Handles one contact on an effect instance: a hit (type 1) records the hit on the contacted
 * entity and throws a randomized particle burst around gEffectContactPos - effect 0x2D when that
 * entity's effect kind is 2 - while type 2 drops effect 5 at the sweep position and runs the
 * contact callback, and type 0 turns the contacted face's normal into euler angles, projects the
 * sweep position (relative to gLevelOrigin) onto that face and spawns effect 5 at the projected
 * point, playing the contact sound once through the flag at +0x50. Every path clears the
 * instance's state word at +0x30.
 */
void handle_plane_contact2(EffectInstance *effect, s32 contactType, void *contact)
{
  f32 angles[3];
  f32 point[3];
  f32 delta[3];
  f32 plane[4];
  f32 matrix[12];
  f32 hitPos[3];
  volatile f32 sp98;
  f32 strength;
  f32 comp;
  f32 ny;
  f32 nz;
  f32 dz;
  f32 len;
  f32 jitter;
  f32 life;
  f32 burstJitter;
  f32 burstSize;
  f32 size;
  f32 dy;
  f32 d;
  f32 dx;
  f32 dist;
  void *target;
  void *targetEffect;
  void *planeEntry;
  if (contactType == 1)
  {
    target = *((void **) (((char *) contact) + 8));
    targetEffect = *((void **) (((char *) target) + 0x6C));
    record_contact_hit(targetEffect, target, effect);
    *(Vec3 *)hitPos = gEffectContactPos;
    if (lookup_effect_kind(*((u8 *) (((char *) targetEffect) + 0x40))) != 2)
    {
      jitter = *(f32 *)0x216320;
      hitPos[0] += random_offset(jitter);
      hitPos[1] += random_offset(jitter);
      hitPos[2] += random_offset(jitter);
      size = random_scaled(*(f32 *)0x216324) + *(f32 *)0x216328;
      life = *(f32 *)0x21632C;
      spawn_scaled_particle(hitPos, &gParticleVelBase, size, random_scaled(life) + life);
      effect->state = 0;
      return;
    }
    burstJitter = *(f32 *)0x216330;
    hitPos[0] += random_offset(burstJitter);
    hitPos[1] += random_offset(burstJitter);
    hitPos[2] += random_offset(burstJitter);
    burstSize = random_scaled(*(f32 *)0x216334) + *(f32 *)0x216338;
    spawn_effect(0x2D, hitPos, &gParticleVelBase, burstSize, random_scaled(*(f32 *)0x21633C) + *(f32 *)0x216340, contactType);
    effect->state = 0;
    return;
  }
  if (contactType == 2)
  {
    point[0] = gSweepState.pos.x;
    point[1] = gSweepState.pos.y;
    point[2] = gSweepState.pos.z;
    spawn_effect(5, point, NULL, 2.0f, *(f32 *)0x216344, 3);
    run_contact_callback(effect, contact);
    effect->state = 0;
  }
  else if (contactType == 0)
  {
    planeEntry = (void *)((*((s32 *) (((char *) (*((s32 **) (((char *) contact) + 0)))) + 0x1C))) + ((*((u16 *) (((char *) (*((s32 **) (((char *) contact) + 4)))) + 8))) * 0x10));
    len = *((f32 *) (((char *) planeEntry) + 0));
    comp = *((f32 *) (((char *) planeEntry) + 8));
    len = __builtin_sqrtf((len * len) + (comp * comp));
    angles[0] = func_8011B7E0(len, -(*((f32 *) (((char *) planeEntry) + 4))));
    angles[1] = func_8011B7E0(-(*((f32 *) (((char *) planeEntry) + 0))), -(*((f32 *) (((char *) planeEntry) + 8))));
    angles[2] = 0;
    build_euler_matrix(angles, matrix);
    dx = gSweepState.pos.x - gLevelOrigin.x;
    point[0] = gSweepState.pos.x;
    point[1] = gSweepState.pos.y;
    point[2] = gSweepState.pos.z;
    delta[0] = gSweepState.pos.x;
    dy = gSweepState.pos.y - gLevelOrigin.y;
    delta[1] = gSweepState.pos.y;
    delta[2] = gSweepState.pos.z;
    dz = gSweepState.pos.z - gLevelOrigin.z;
    delta[0] = dx;
    delta[1] = dy;
    delta[2] = dz;
    comp = *((f32 *) (((char *) planeEntry) + 0));
    plane[0] = comp;
    ny = *((f32 *) (((char *) planeEntry) + 4));
    plane[1] = ny;
    nz = *((f32 *) (((char *) planeEntry) + 8));
    plane[2] = nz;
    d = *((f32 *) (((char *) planeEntry) + 0xC));
    dist = ((((dx * comp) + (dy * ny)) + (dz * nz)) + d) * (*(f32 *)0x216348);
    plane[3] = d;
    point[0] = gSweepState.pos.x - (*((f32 *) (((char *) planeEntry) + 0))) * dist;
    point[1] = gSweepState.pos.y - (*((f32 *) (((char *) planeEntry) + 4))) * dist;
    point[2] = gSweepState.pos.z - (*((f32 *) (((char *) planeEntry) + 8))) * dist;
    strength = *(f32 *)0x21634C;
    sp98 = dist;
    spawn_effect(5, point, NULL, 2.0f, strength, 3);
    if (!(effect->flags & 4))
    {
      play_contact_sound(effect);
      effect->flags |= 4;
    }
  }
  effect->state = 0;
}
