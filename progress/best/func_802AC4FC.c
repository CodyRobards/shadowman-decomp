s32 func_80109918(void *, s32, s16);
s32 func_802401D0(f32 *, f32 *, s32);
s32 func_802A7CD4();
extern s32 D_8005EA30;
extern s32 D_8006A510;
extern s32 D_8006A5B4;
inline static s32 *inline_fn()
{
  return &D_8006A510;
}

inline static char *inline_fn2(void *arg0, int arg1)
{
  return ((char *) arg0) + arg1;
}

void func_802AC4FC(void *arg0)
{
  f32 sp10[4];
  f32 sp20;
  f32 sp24;
  f32 sp28;
  f32 sp30;
  f32 sp34;
  f32 sp38;
  f32 temp_a3;
  f32 temp_f0;
  f32 temp_t0;
  f32 temp_t1;
  void *temp_v1;
  func_802A7CD4();
  *((f32 *) inline_fn2(arg0, 0x20)) = *((f32 *) ((f32 *) 0x2165F4));
  *((s32 *) inline_fn2(arg0, 0x40)) = 7;
  *((f32 *) inline_fn2(arg0, 0x34)) = *((f32 *) ((f32 *) 0x2165F8));
  sp10[1] = *((f32 *) inline_fn2(arg0, 0x6C));
  sp10[3] = *((f32 *) inline_fn2(arg0, 0x74));
  sp10[2] = *((s32 *) inline_fn2(arg0, 0x70));
  temp_f0 = *((f32 *) 0x2165FC);
  sp10[3] *= temp_f0;
  sp10[2] *= temp_f0;
  sp10[1] *= temp_f0;
  temp_a3 = *((f32 *) inline_fn2(arg0, 0x54));
  temp_t0 = *((f32 *) inline_fn2(arg0, 0x58));
  temp_t1 = *((f32 *) inline_fn2(arg0, 0x5C));
  sp30 = temp_a3;
  sp34 = temp_t0;
  sp38 = temp_t1;
  sp20 = temp_a3;
  sp24 = temp_t0;
  sp28 = temp_t1;
  D_8006A5B4 = 1;
  sp30 += sp10[1];
  sp34 += sp10[2];
  sp38 += sp10[3];
  func_802401D0(&sp20, &sp30, 0x41800000);
  if ((*((s32 *) inline_fn2(&D_8006A510, 0x78))) == 1)
  {
    temp_v1 = (*((s32 *) inline_fn2(*((s32 **) inline_fn2(inline_fn(), 0x8C)), 0x1C))) + ((*((u16 *) inline_fn2(*((s32 **) inline_fn2(inline_fn(), 0x90)), 8))) * 0x10);
    *((s32 **) inline_fn2(arg0, 0xC)) = temp_v1;
    *((f32 *) inline_fn2(arg0, 0x84)) = (f32) (-(((((*((f32 *) inline_fn2(temp_v1, 0))) * (*((f32 *) inline_fn2(&D_8005EA30, 0)))) - (*((f32 *) inline_fn2(temp_v1, 0xC)))) + ((*((f32 *) inline_fn2(temp_v1, 4))) * (*((f32 *) inline_fn2(&D_8005EA30, 4))))) + ((*((f32 *) inline_fn2(temp_v1, 8))) * (*((f32 *) inline_fn2(&D_8005EA30, 8))))));
    *((f32 *) inline_fn2(arg0, 0x60)) = (f32) (*((f32 *) inline_fn2(inline_fn(), 0x80)));
    *((f32 *) inline_fn2(arg0, 0x64)) = (f32) (*((f32 *) inline_fn2(inline_fn(), 0x84)));
    *((f32 *) inline_fn2(arg0, 0x68)) = (f32) (*((f32 *) inline_fn2(inline_fn(), 0x88)));
  }
  else
  {
    *((s32 **) inline_fn2(arg0, 0xC)) = NULL;
  }
  *((s32 *) inline_fn2(arg0, 0x1C)) = func_80109918(arg0 + 0x54, 0x7F, *((s16 *) 0x216C2C));
}

