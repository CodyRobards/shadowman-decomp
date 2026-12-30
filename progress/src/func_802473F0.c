s32 advance_object_animation(s32);
s32 transform_and_draw_object(s32, s16);
s32 update_effect_channel(volatile short);
s32 setup_effect_object(void *);
s32 func_8026BA68(s16, s32);
extern f32 gTransitionRadiusSq;
extern s32 gUpdateFlags;
extern s32 gAltViewActive;
extern s32 gCameraTargets;
extern s32 gTransitionCenter;
extern u8 gEffectState[];
inline static int inline_fn(s16 arg0)
{
  return gEffectState[arg0 + 0x2C] & 1;
}

void func_802473F0(void *arg0)
{
  f32 temp_fv0;
  f32 temp_fv0f;
  f32 temp_fv1f;
  s16 temp_a0;
  s32 temp_s0;
  void *temp_v0;
  if (gAltViewActive != 0)
  {
    func_8026BA68(*((s16 *) (((char *) arg0) + 0x14)), 0);
    return;
  }
  if ((gUpdateFlags & 2) && ((!(gTransitionRadiusSq > 0.0f)) || ((temp_v0 = ((*((s16 *) (((char *) arg0) + 0x14))) << 6) + gCameraTargets, temp_fv0f = (*((f32 *) (((char *) temp_v0) + 0x24))) - (*((f32 *) (((char *) (&gTransitionCenter)) + 0))), temp_fv1f = (*((f32 *) (((char *) temp_v0) + 0x28))) - (*((f32 *) (((char *) (&gTransitionCenter)) + 4))), temp_fv0 = (*((f32 *) (((char *) temp_v0) + 0x2C))) - (*((f32 *) (((char *) (&gTransitionCenter)) + 8))), !((((temp_fv0f * temp_fv0f) + (temp_fv1f * temp_fv1f)) + (temp_fv0 * temp_fv0)) < gTransitionRadiusSq)))))
  {
    temp_a0 = *((s16 *) (((char *) arg0) + 0x14));
    if (inline_fn(temp_a0))
    {
      setup_effect_object(arg0);
      update_effect_channel(*((s16 *) (((char *) arg0) + 0x14)));
      func_8026BA68(*((s16 *) (((char *) arg0) + 0x14)), 0);
      return;
    }
    func_8026BA68(temp_a0, 0);
    temp_s0 = *((s32 *) (((char *) arg0) + 8));
    advance_object_animation(temp_s0);
    transform_and_draw_object(temp_s0, *((s16 *) (((char *) arg0) + 0x14)));
  }
}


