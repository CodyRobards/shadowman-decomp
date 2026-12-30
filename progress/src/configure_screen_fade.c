extern s32 D_8002C0F0;
extern f32 gCurrentFadeValue;
extern f32 gCurrentFadeEnd;
extern f32 gCurrentFadeStart;
extern s32 gCurrentFadeColor;
extern s32 D_8006A9A8;
extern s32 gActiveFadeMode;
extern s32 gScreenFadeRange;
extern s32 gScreenFadeRangeOffset;
void configure_screen_fade(s32 arg0, f32 arg1, f32 arg2, s32 arg3)
{
  f32 temp_fv0f;
  f32 temp_fv1;
  f32 temp_fv1f;
  f32 var_fv0f;
  if (arg0 == gActiveFadeMode)
  {
    do
    {
      if (((arg1 != gCurrentFadeStart) || (arg2 != gCurrentFadeEnd)) || (arg3 != gCurrentFadeColor))
      {
        goto block_5;
      }
    }
    while (0);
  }
  else
  {
    block_5:
    gActiveFadeMode = arg0;

    if (((D_8006A9A8 & 1) || (arg0 & 1)) || (!(D_8002C0F0 & 0x40)))
    {
      gCurrentFadeValue = *((f32 *) 0x2027D4);
      return;
    }
    do
    {
      temp_fv1 = arg2; temp_fv1 -= arg1;
      if (arg1 > 0.0f)
      {
        temp_fv0f = *((f32 *) 0x2027D8); var_fv0f = temp_fv0f - ((arg1 / temp_fv1) * temp_fv0f);
      }
      else
      {
        var_fv0f = *((f32 *) 0x2027DC);
      }
      temp_fv1f = gCurrentFadeValue;
    }
    while (0);
    {
      f32 v = *((f32 *) 0x2027E0);
      if (v < temp_fv1f)
      {
        gCurrentFadeValue = arg2;
      }
      else
      {
        gCurrentFadeValue = v;
      }
    }
    gScreenFadeRange = (s32) temp_fv1;
    gCurrentFadeColor = arg3;
    gScreenFadeRangeOffset = (s32) (var_fv0f - temp_fv1);
  }
}


