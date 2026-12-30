extern s32 gSystemFlags;
extern f32 gCurrentFadeValue;
extern f32 gCurrentFadeEnd;
extern f32 gCurrentFadeStart;
extern s32 gCurrentFadeColor;
extern s32 gRequestedFadeMode;
extern s32 gActiveFadeMode;
extern s32 gScreenFadeRange;
extern s32 gScreenFadeRangeOffset;
/**
 * Selects the active screen fade. If mode, start/end values and colour match the stored fade, it
 * leaves everything unchanged. Otherwise it stores the new mode; when fading is disabled (requested or
 * new mode bit 0 set, or system flag 0x40 clear) it snaps the current fade value to a fixed ROM
 * constant and returns. When fading is enabled it computes the range (end-start) and offset, clamps
 * the current fade value against a ROM limit, and stores the range, offset and colour for
 * update_screen_fade to draw.
 */
void configure_screen_fade(s32 mode, f32 startValue, f32 endValue, s32 color)
{
  f32 fadeConstant;
  f32 rangeFloat;
  f32 previousValue;
  f32 offsetFloat;
  if (mode == gActiveFadeMode)
  {
    do
    {
      if (((startValue != gCurrentFadeStart) || (endValue != gCurrentFadeEnd)) || (color != gCurrentFadeColor))
      {
        goto block_5;
      }
    }
    while (0);
  }
  else
  {
    block_5:
    gActiveFadeMode = mode;

    if (((gRequestedFadeMode & 1) || (mode & 1)) || (!(gSystemFlags & 0x40)))
    {
      gCurrentFadeValue = *((f32 *) 0x2027D4);
      return;
    }
    do
    {
      rangeFloat = endValue; rangeFloat -= startValue;
      if (startValue > 0.0f)
      {
        fadeConstant = *((f32 *) 0x2027D8); offsetFloat = fadeConstant - ((startValue / rangeFloat) * fadeConstant);
      }
      else
      {
        offsetFloat = *((f32 *) 0x2027DC);
      }
      previousValue = gCurrentFadeValue;
    }
    while (0);
    {
      f32 limitValue = *((f32 *) 0x2027E0);
      if (limitValue < previousValue)
      {
        gCurrentFadeValue = endValue;
      }
      else
      {
        gCurrentFadeValue = limitValue;
      }
    }
    gScreenFadeRange = (s32) rangeFloat;
    gCurrentFadeColor = color;
    gScreenFadeRangeOffset = (s32) (offsetFloat - rangeFloat);
  }
}


