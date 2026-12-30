typedef struct 
{
  s32 a;
  s32 b;
  s32 c;
} Triple;
extern s32 transform_motion_point();
extern void func_802667A4();
extern void func_802667B8();
extern void init_effect_channel();
extern void set_effect_channel_flag();
extern s32 spawn_effect_at();
extern void play_indexed_sound();
extern s32 D_2178CC[];
extern Triple gAimEffectAnchor0;
extern Triple gAimEffectAnchor1;
extern s32 gCameraMotion[];
extern s32 gCameraTransform[];
extern f32 D_0020DEEC;
inline static float inline_fn(Triple *arg0, f32 *arg1)
{
  return ((f32 *) arg0)[2] * arg1[5];
}

inline static float inline_fn2(f32 arg0, f32 arg1)
{
  return arg0 * arg1;
}

inline static f32 *inline_fn23(Triple *arg0)
{
  return (f32 *) arg0;
}

/**
 * Spawns a camera-aim effect for slot 0/1 (called by the tiny wrappers at 802666E4/80266700):
 * transforms the slot's anchor point by camera-motion node 9 or 0xD, builds a velocity by rotating (0,
 * ROM constant, 0) with the camera matrix, and spawns gCameraAimEffectDef there. If the spawn fails it
 * plays sound 0x48 at the point, then starts the slot's effect channel with its flag cleared.
 */
void spawn_camera_motion_aim_effect(s32 arg0)
{
  Triple t;
  s32 sp28[3];
  f32 sp38[3];
  f32 *m;
  f32 *temp;
  f32 *temp3;
  f32 *temp4;
  switch (arg0)
  {
    case 0:
      t = gAimEffectAnchor0;
      transform_motion_point(gCameraMotion, 9, (s32 *) (&t), sp28);
      break;

    case 1:
      t = gAimEffectAnchor1;
      transform_motion_point(gCameraMotion, 0xD, (s32 *) (&t), sp28);
      break;

  }

  temp = (f32 *) (((u8 *) gCameraTransform) + 4);
  m = temp;
  ((f32 *) (&t))[0] = 0;
  ((f32 *) (&t))[2] = 0;
  ((f32 *) (&t))[1] = *(f32 *)0x0020DEEC;
  temp3 = inline_fn23(&t);
  sp38[0] = inline_fn2(temp3[1], temp[1]) + (temp3[2] * m[2]);
  sp38[1] = inline_fn2(inline_fn23(&t)[1], m[4]) + inline_fn(&t, m);
  sp38[2] = inline_fn2((temp4 = inline_fn23(&t))[1], m[7]) + inline_fn2(temp4[2], m[8]);
  if (spawn_effect_at(sp28, sp38, D_2178CC, 0, 0, 0) == 0)
  {
    play_indexed_sound(sp28, 0x48);
  }
  init_effect_channel(arg0, 1);
  set_effect_channel_flag(arg0, 0);
}

