f32 sqrtf(f32, f32);
f32 random_offset(f32);
f32 random_scaled(f32);
void build_euler_matrix(f32 *, f32 (*)[3]);
s32 spawn_effect(s32, f32 *, f32 *, f32, f32, s32);
s32 spawn_scaled_particle(f32 *, f32 *, f32, f32);
s32 run_contact_callback(void *, void *);
s32 play_contact_sound(void *);
s32 lookup_effect_kind(u8);
s32 record_contact_hit(void *, void *, void *);
typedef struct { f32 x, y, z; } Vec3;
extern Vec3 gEffectContactPos;
typedef struct { f32 x, y, z; } Vec3b;
extern Vec3b gLevelOrigin;
typedef struct { u8 pad00[0x80]; f32 x, y, z; } D6A510_t;
extern D6A510_t gSweepState;
extern f32 gParticleVelBase;
typedef struct { f32 f[4]; } Vec4;

/**
 * Handles a contact between an effect instance and a level plane: a hit (type 1) records the hit
 * and throws randomized impact particles around gEffectContactPos - effect 0x2D when the contacted
 * entity's effect kind is 2 - while type 2 only runs the contact callback, and type 0 turns the
 * plane's normal into euler angles, projects the sweep point onto that plane and spawns effects 3
 * and 5 at the projected spot, playing the contact sound once through the flag at +0x50. Every
 * path clears the instance's state word at +0x30.
 */
void handle_plane_contact(void *effect, s32 contactType, void *contact)
{
  Vec3 angles;
  Vec3 point;
  Vec3 dir;
  Vec3 delta;
  Vec4 plane;
  f32 matrix[12];
  Vec3 hitPos;
  f32 temp_f0;
  f32 temp_f0_3;
  f32 temp_f0_4;
  f32 temp_f12;
  f32 temp_f1;
  f32 temp_f1_2;
  f32 temp_f20;
  f32 temp_f20_2;
  f32 temp_f20_3;
  f32 temp_f20_5;
  f32 temp_f21;
  f32 temp_f21_2;
  f32 temp_f2;
  f32 temp_f2_2;
  f32 temp_f9;
  f32 sweepX;
  f32 sweepY;
  f32 sweepZ;
  f32 originX;
  f32 originY;
  f32 originZ;
  void *target;
  void *targetEffect;
  void *planeEntry;
  f32 zero;
  if (contactType == 1)
  {
    f32 temp_f21_arm;
    target = *(void **)((char *)contact + 8);
    targetEffect = *(void **)((char *)target + 0x6C);
    record_contact_hit(targetEffect, target, effect);
    hitPos = gEffectContactPos;
    if (lookup_effect_kind(*(u8 *)((char *)targetEffect + 0x40)) != 2)
    {
      temp_f20 = *(f32 *)0x216354;
      hitPos.x += random_offset(temp_f20);
      hitPos.y += random_offset(temp_f20);
      hitPos.z += random_offset(temp_f20);
      temp_f21_arm = random_scaled(*(f32 *)0x216358) + *(f32 *)0x21635C;
      temp_f20_2 = *(f32 *)0x216360;
      spawn_scaled_particle(&hitPos.x, &gParticleVelBase, temp_f21_arm, random_scaled(temp_f20_2) + temp_f20_2);
      *(s32 *)((char *)effect + 0x30) = 0;
      return;
    }
    temp_f20_3 = *(f32 *)0x216364;
    hitPos.x += random_offset(temp_f20_3);
    hitPos.y += random_offset(temp_f20_3);
    hitPos.z += random_offset(temp_f20_3);
    temp_f20_3 = random_scaled(*(f32 *)0x216368) + *(f32 *)0x21636C;
    spawn_effect(0x2D, &hitPos.x, &gParticleVelBase, temp_f20_3, random_scaled(*(f32 *)0x216370) + *(f32 *)0x216374, 1);
    *(s32 *)((char *)effect + 0x30) = 0;
    return;
  }
  if (contactType == 2)
  {
    run_contact_callback(effect, contact);
    *(s32 *)((char *)effect + 0x30) = 0;
  }
  else if (contactType == 0)
  {
    planeEntry = (void *)((*(s32 *)((char *)(*(void **)((char *)contact + 0)) + 0x1C)) + ((*(u16 *)((char *)(*(void **)((char *)contact + 4)) + 8)) * 0x10));
    temp_f12 = *(f32 *)((char *)planeEntry + 0);
    temp_f0 = *(f32 *)((char *)planeEntry + 8);
    angles.x = sqrtf(__builtin_sqrtf((temp_f12 * temp_f12) + (temp_f0 * temp_f0)), -*(f32 *)((char *)planeEntry + 4));
    angles.y = sqrtf(-*(f32 *)((char *)planeEntry + 0), -*(f32 *)((char *)planeEntry + 8));
    angles.z = 0;
    build_euler_matrix(&angles.x, (f32 (*)[3])matrix);
    sweepX = gSweepState.x;
    sweepY = gSweepState.y;
    sweepZ = gSweepState.z;
    originX = gLevelOrigin.x;
    originY = gLevelOrigin.y;
    originZ = gLevelOrigin.z;
    temp_f1 = sweepX - originX;
    point.x = sweepX;
    point.y = sweepY;
    point.z = sweepZ;
    delta.x = sweepX;
    temp_f2 = sweepY - originY;
    delta.y = sweepY;
    delta.z = sweepZ;
    temp_f9 = sweepZ - originZ;
    delta.x = temp_f1;
    delta.y = temp_f2;
    delta.z = temp_f9;
    temp_f0 = *(f32 *)((char *)planeEntry + 0);
    plane.f[0] = temp_f0;
    temp_f0_3 = *(f32 *)((char *)planeEntry + 4);
    plane.f[1] = temp_f0_3;
    temp_f0_4 = *(f32 *)((char *)planeEntry + 8);
    plane.f[2] = temp_f0_4;
    temp_f2_2 = *(f32 *)((char *)planeEntry + 0xC);
    temp_f1_2 = (((temp_f1 * temp_f0) + (temp_f2 * temp_f0_3)) + (temp_f9 * temp_f0_4) + temp_f2_2) * (*(f32 *)0x216378);
    plane.f[3] = temp_f2_2;
    point.x = sweepX - (*(f32 *)((char *)planeEntry + 0) * temp_f1_2);
    point.y = sweepY - (*(f32 *)((char *)planeEntry + 4) * temp_f1_2);
    {
      f32 normal_z = *(f32 *)((char *)planeEntry + 8);
      f32 scaled_z;
      temp_f21_2 = *(f32 *)0x21637C;
      scaled_z = normal_z * temp_f1_2;
      { volatile f32 spA8 = temp_f1_2; }
      zero = 0.0f;
      dir.z = zero;
      dir.x = zero;
      point.z = sweepZ - scaled_z;
    }
    dir.y = random_scaled(temp_f21_2) + *(f32 *)0x216380;
    temp_f20_5 = *(f32 *)0x216384;
    temp_f21 = random_scaled(temp_f20_5) + *(f32 *)0x216388;
    spawn_effect(3, &point.x, &dir.x, temp_f21, random_scaled(temp_f20_5) + *(f32 *)0x21638C, 1);
    spawn_effect(5, &point.x, NULL, temp_f21_2, *(f32 *)0x216390, 3);
    if (!(*(u8 *)((char *)effect + 0x50) & 4))
    {
      play_contact_sound(effect);
      *(u8 *)((char *)effect + 0x50) = *(u8 *)((char *)effect + 0x50) | 4;
    }
  }
  *(s32 *)((char *)effect + 0x30) = 0;
}
