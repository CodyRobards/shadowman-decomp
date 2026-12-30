s32 get_sector_at_point(void *);
void func_8025CF70(void *, void *);
void set_active_model(s32, s32, s32);
extern s32 gRegionVisibleBits;
extern s32 gActiveModelId;
extern s32 D_8005E6F0;
extern char *gCurrentLevel;
extern s32 gObjectList;
extern char *gView;
inline static float inline_fn(float arg0, f32 arg1, f32 arg2)
{
  return arg0 + (arg1 * arg2);
}

void func_8025CE84(void)
{
  f32 a;
  f32 b;
  f32 c;
  f32 d;
  s32 idx;
  char *p;
  set_active_model(gObjectList, gActiveModelId, 0);
  idx = get_sector_at_point(gView);
  p = (*((char **) (gCurrentLevel + 8))) + (idx * 0x28);
  a = (f32) (*((s16 *) (p + 0x18)));
  a = a - (*((f32 *) (gView + 0x30)));
  b = ((f32) (*((s16 *) (p + 0x1A)))) - (*((f32 *) (gView + 0x34)));
  c = ((f32) (*((s16 *) (p + 0x1C)))) - (*((f32 *) (gView + 0x38)));
  a = inline_fn(inline_fn(a * a, b, b), c, c);
  d = ((f32) (*((u16 *) (p + 0x1E)))) + (*((f32 *) 0x20A194));
  D_8005E6F0 = idx;
  if ((d * d) < a)
  {
    gRegionVisibleBits = 0;
  }
  else
  {
    gRegionVisibleBits = *((s32 *) (p + 0x20));
  }
}


