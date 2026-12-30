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
void spawn_motion_particle_and_shake_camera(void)
{
  s32 sp20[4];
  s32 *p;
  f32 temp_fa0;
  f32 temp_fv0f;
  u8 *temp_v1;
  u8 *temp;
  p = sp20;
  transform_motion_point(D_8007AF84, gMotionPointIndex, &gEmitterLocalPoint, p, *((f32 *) 0x214D88), *((f32 *) 0x214D8C), 0);
  spawn_particle_with_jittered_trail(&gCameraPos, p);
  temp = (u8 *) (&gWeaponInfo);
  temp_v1 = (u8 *) ((gActor[0x40] * 0x6C) + temp);
  temp_fa0 = (f32) (temp_v1[0x24] * 0x64);
  temp_fv0f = (temp_fa0 * (*((f32 *) (temp_v1 + 0x34)))) * (*((f32 *) 0x214D90));
  gActor[0x41] = (unsigned short) ((u8) (gActor[0x41] + (((s32) temp_fv0f) / 100)));
  add_camera_shake(temp_fa0, gBody + 0x24, 4, -1);
}

