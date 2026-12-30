extern char gEffectDelta[];
#define arg0 p
s32 playSound(s32, void *, s32);
s32 point_hits_box_list(void *, s32, s32);
f32 distance_sq_between_points(void *, s32 *);
s32 add_camera_shake(f32, void *, s32, s32);
s32 func_802A0D54(void *);
extern u8 gCameraPos[];
extern u8 gEffectFrameTimes[];
struct Vec3
{
  s32 x;
  f32 y;
  s32 z;
};
void func_802A0B68(u8 *p)
{
  struct Vec3 v;
  f32 temp_fv0;
  f32 temp_fv0f;
  s32 var_s1;
  temp_fv0 = (*((f32 *) (p + 0x54))) - (*((f32 *) (((u8 *)&gEffectDelta))));
  *((f32 *) (p + 0x54)) = temp_fv0;
  if (temp_fv0 <= 0.0f)
  {
    *((f32 *) (p + 0x54)) = 0.0f;
  }
  if ((*((s8 *) (p + 0x73))) == 0)
  {
    if ((*((f32 *) (p + 0x54))) <= (*((f32 *) 0x215EFC)))
    {
      playSound(0x18B, arg0, 0);
      *((s8 *) (p + 0x73)) = 1;
      *((f32 *) (p + 0x54)) = (f32) (*((f32 *) (p + 0xC)));
    }
  }
  else
    if ((*((f32 *) (p + 0x54))) <= (*((f32 *) 0x215F00)))
  {
    *((s8 *) (p + 0x73)) = 0;
    *((f32 *) (p + 0x54)) = (f32) (*((f32 *) (p + 0x10)));
  }
  else
  {
    if (point_hits_box_list(arg0, 0x42C80000, 0) != 0)
    {
      func_802A0D54(arg0);
    }
    if ((*((f32 *) (p + 0x14))) <= 0.0f)
    {
      v = *((struct Vec3 *) p);
      v.y += *((f32 *) 0x215F04);
      var_s1 = 0;
      if ((distance_sq_between_points(gCameraPos, (s32 *) (&v)) < (*((f32 *) 0x215F08))) || ((v.y += *((f32 *) 0x215F0C), distance_sq_between_points(gCameraPos, (s32 *) (&v)) < (*((f32 *) 0x215F10)))))
      {
        var_s1 = 1;
      }
 do { if (var_s1 != 0) { add_camera_shake(*((f32 *) 0x215F14), arg0, 3, -1); *((f32 *) (p + 0x14)) = *((f32 *) 0x215F18); } } while (0);
    }
  }
  temp_fv0f = *((f32 *) (p + 0x14));
  if (temp_fv0f > 0.0f)
  {
    *((f32 *) (p + 0x14)) = (f32) (temp_fv0f - (*((f32 *) (((u8 *)&gEffectDelta)))));
  }
}

