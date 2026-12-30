s32 draw_string_at(s32 *, s32, s16, s16, s32, s32, s32, s32);
extern s32 D_1007A0;
extern u16 gScreenWidth;
extern u16 gScreenHeight;
extern f32 D_80058E20[16];
extern f32 *gView;
extern f32 fabsf(f32);
inline static float inline_fn(f32 arg0)
{
  return D_80058E20[2] * arg0;
}

inline static float inline_fn2(f32 arg0, f32 arg1)
{
  return arg0 * arg1;
}

/**
 * Projects a world point to screen space and draws text there. arg0/arg1 are world x/y; arg2 carries
 * world z as float bits in an s32 (reinterpreted via the bits union - original typing kept for the
 * match); arg3 is the NUL-terminated string pointer, also carried as s32 (0 = draw nothing). Uses the
 * 4x4 matrix D_80058E20: clipZ (row 2) must exceed the constant at 0x20012C, clipW (row 3) must be
 * non-zero, then clipX/clipY (rows 0/1) are perspective-divided and scaled/translated by the view
 * fields at gView+0xCC/+0xD4 (scale) and +0xE0/+0xE4 (offset). The string is drawn white via
 * draw_string_at only
 */
void draw_world_text(f32 arg0, f32 arg1, s32 worldZBits, s32 text)
{
  union 
  {
    s32 i;
    f32 f;
  } bits;
  f32 clipZMin;
  f32 worldZ;
  f32 clipZ;
  f32 clipW;
  f32 clipX;
  f32 clipY;
  f32 screenXf;
  f32 screenYf;
  s32 screenX;
  s32 screenY;
  bits.i = worldZBits;
  worldZ = bits.f;
  {
    f32 *view = gView;
    if (text != 0)
    {
      clipZ = (D_80058E20[2] * arg0) + (D_80058E20[6] * arg1) + (D_80058E20[10] * worldZ) + D_80058E20[14];
      clipZMin = *((f32 *) 0x20012C);
      if (!(clipZ <= clipZMin))
      {
        clipW = (D_80058E20[3] * arg0) + (D_80058E20[7] * arg1) + (D_80058E20[11] * worldZ) + D_80058E20[15];
        if (clipW != 0.0f)
        {
          clipX = inline_fn2(D_80058E20[0], arg0);
          clipX += inline_fn2(D_80058E20[4], arg1);
          clipX += inline_fn2(D_80058E20[8], worldZ);
          clipX += D_80058E20[12];
          clipY = inline_fn2(D_80058E20[1], arg0);
          clipY += inline_fn2(D_80058E20[5], arg1);
          clipY += inline_fn2(D_80058E20[9], worldZ);
          clipY += D_80058E20[13];
          screenXf = inline_fn2(clipX / clipW, view[0xCC / 4]) + view[0xE0 / 4];
          screenYf = inline_fn2(clipY / clipW, view[0xD4 / 4]) + view[0xE4 / 4];
          {
            f32 depthRatio = clipZ / clipW;
            screenX = (s32) screenXf; screenY = (s32) screenYf;
            if (((((s16) screenX) < gScreenWidth) && (((s16) screenY) < gScreenHeight)) && (!((*((f32 *) 0x200130)) < fabsf(depthRatio))))
            {
              draw_string_at(&D_1007A0, text, (s16) screenX, (s16) screenY, 255, 255, 255, 255);
            }
          }
        }
      }
    }
  }
}

