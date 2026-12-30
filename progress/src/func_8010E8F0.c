extern s32 segment_point_within_radius(s32, s32, f32, void *, f32);
extern void add_camera_shake(f32, s32, s32, s32);
extern char gWeaponInfo[];
extern s32 gBody;
extern u8 gCameraMotion[];
extern char gCameraPos[];
extern u8 *gActor;
s32 func_8010E8F0(s32 arg0, s32 arg1, f32 arg2)
{
  f32 a2;
  f32 thr;
  u8 *base;
  u8 *p;
  s32 n;
  u8 pad[16];

  a2 = arg2;
  thr = *((f32 *) 0x1020DC);
  if (0)
  {
    pad[0] = 0;
  }
  if (segment_point_within_radius(arg0, arg1, a2, gCameraPos, thr) != 0)
  {
    base = gCameraMotion;
    n = *((s16 *) (base + 0x3E));
    p = *((u8 **) (base + 0x40));
    if ((n--) != 0)
    {
      f32 y = thr;
      do {
      char *table = gWeaponInfo;
      if (segment_point_within_radius(arg0, arg1, a2, p + 0x24, y) != 0)
      {
        s32 idx = gActor[0x40];
        s32 v = table[(idx * 0x6C) + 0x24];
        add_camera_shake((f32) (v * 100), gBody + 0x24, 7, n + 0x16);
        return 1;
      }
      p += 0x40;
      } while ((n--) != 0);
    }
  }
  return 0;
}


