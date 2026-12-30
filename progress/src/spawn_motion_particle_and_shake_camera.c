void transform_motion_point(s32, s32, s32 *, s32 *, f32, f32, s32);
void add_camera_shake(f32, s32, s32, s32);
void spawn_particle_with_jittered_trail(s32 *, s32 *);
extern s32 gWeaponInfo;
extern s32 gMotionPointIndex;
extern s32 gEmitterLocalPoint;
extern s32 gBody;
extern s32 gCameraPos;
extern s32 D_8007AF84;
extern u8 *gActor;
/**
 * Transforms the current motion point into world space and spawns a jittered-trail particle at the
 * camera position using it as the initial velocity. It then derives the camera-shake strength from the
 * current weapon entry (indexed by the actor byte at +0x40), advances the actor counter byte at +0x41
 * by a scaled fraction of that strength, and adds the shake at the body position.
 */
void spawn_motion_particle_and_shake_camera(void)
{
  s32 worldPoint[4];
  s32 *worldPointPtr;
  f32 shakeStrength;
  f32 shakeIncrement;
  u8 *weaponEntry;
  u8 *weaponInfoBase;
  worldPointPtr = worldPoint;
  transform_motion_point(D_8007AF84, gMotionPointIndex, &gEmitterLocalPoint, worldPointPtr, *((f32 *) 0x214D88), *((f32 *) 0x214D8C), 0);
  spawn_particle_with_jittered_trail(&gCameraPos, worldPointPtr);
  weaponInfoBase = (u8 *) (&gWeaponInfo);
  weaponEntry = (u8 *) ((gActor[0x40] * 0x6C) + weaponInfoBase);
  shakeStrength = (f32) (weaponEntry[0x24] * 0x64);
  shakeIncrement = (shakeStrength * (*((f32 *) (weaponEntry + 0x34)))) * (*((f32 *) 0x214D90));
  gActor[0x41] = (unsigned short) ((u8) (gActor[0x41] + (((s32) shakeIncrement) / 100)));
  add_camera_shake(shakeStrength, gBody + 0x24, 4, -1);
}

