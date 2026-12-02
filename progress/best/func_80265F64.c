s32 func_80108B30(void);
s32 func_80109DB4(s32);
s32 func_8011BA20(s32 *, s32, s32);
s32 func_8022B114(s32, f32, f32, s32);
s32 func_8023E724(s32 *, s32, s32 *, f32 *);
s32 func_802401D0(s32 *, f32 *, f32);
s32 func_802645F0(s32, f32 *, f32 *);
s32 func_80265E80(f32 *, s32);
s32 func_8026600C(s32 *, s32, s32 *);
s32 func_80266018();
s32 func_80266140();
s32 func_80266144();
s32 func_802661A0(s32 *);
s32 func_80266268();
s32 func_8026B618(s32, s32);
s32 func_8026B718(s32, s32);
s32 func_802A5EC4(f32 *, f32 *, s32 *, s32, s32, s32);
s32 func_802A6548(s32 *, s32);
extern s32 D_2179AC;
extern s8 D_80030E59;
extern s32 D_80030EC0;
extern s32 D_80030ECC;
extern s32 D_800458F0;
extern s32 D_8006A510;
extern s32 D_8006A5B4;
extern s32 D_800752D0;
extern s32 D_80075518;
extern s32 D_80075568;
extern s32 D_8007558C;
extern s32 D_80075598;
extern s32 D_8007BB10;
extern s32 D_8007BDE8;
extern void *D_8005EA2C;
inline static s8 *inline_fn()
{
  return (s8 *) (&D_8006A510);
}

inline static s8 *inline_fn2()
{
  return (s8 *) (&D_80075518);
}

inline static s8 *inline_fn23(void *arg0)
{
  return ((s8 *) arg0) + 0x1C;
}

void func_80265F64(s32 arg0)
{
  s32 sp48[4];
  f32 sp28[4];
  s32 sp18[2];
  f32 sp20;
  f32 sp38[4];
  s32 frame_pad[2];
  f32 temp_fs0;
  f32 temp_ft0;
  f32 temp_fv0;
  f32 temp_fv0f;
  s32 sp58[4];
  void *temp_v0;
  f32 temp;
  func_8011BA20(sp48, 0, 0xC);
  func_8011BA20(sp58, 0, 0xC);
  if (arg0 == 0)
  {
    sp18[1] = sp48[1]; sp18[0] = sp48[0]; sp20 = sp48[2];
    do
    {
      func_8023E724(&D_80075518, 9, &D_80030EC0, sp28);
    }
    while (0);
    goto common_80266018;
  }
  do
  {
    if (arg0 == 1)
    {
      sp18[1] = sp58[1]; sp18[0] = sp58[0]; sp20 = sp58[2];
      do
      {
        func_8023E724(&D_80075518, 0xD, &D_80030ECC, sp28);
      }
      while (0);
    }
  }
  while (0);
  common_80266018:
  temp = *((f32 *) 0x20DEDC);

  temp_fs0 = temp; sp18[0] = 0; sp18[1] = 0; sp20 = temp_fs0;
  if (D_800752D0 != 0)
  {
    sp28[0] = *((f32 *) (((s8 *) D_8005EA2C) + 0)); sp28[1] = *((f32 *) (((s8 *) D_8005EA2C) + 4)); sp28[2] = *((f32 *) (((s8 *) D_8005EA2C) + 8));
    do
    {
      do
      {
        func_80265E80(sp28, arg0);
      }
      while (0);
    }
    while (0);
    sp38[0] = (*((f32 *) (((s8 *) (&D_8007BB10)) + 0))) - sp28[0]; sp38[1] = (*((f32 *) (((s8 *) (&D_8007BB10)) + 4))) - sp28[1]; sp38[2] = (*((f32 *) (((s8 *) (&D_8007BB10)) + 8))) - sp28[2];
    goto join_80266144;
  }
  if (((s32 *) (&D_8007BDE8))[arg0] != 0)
  {
    func_802645F0(arg0, sp38, sp28);
    sp38[0] *= temp_fs0; sp38[1] *= temp_fs0; sp38[2] *= temp_fs0;
    goto join_80266144;
  }
  temp_v0 = ((s8 *) (&D_80075598)) + 4; temp_fv0f = *((f32 *) (((s8 *) sp18) + 4)); temp_ft0 = *((f32 *) (((s8 *) sp18) + 8)); sp38[0] = (temp_fv0f * (*((f32 *) (((s8 *) temp_v0) + 4)))) + (temp_ft0 * (*((f32 *) (8 + ((s8 *) temp_v0))))); sp38[1] = (temp_fv0f * (*((f32 *) (((s8 *) temp_v0) + 0x10)))) + (temp_ft0 * (*((f32 *) (((s8 *) temp_v0) + 0x14)))); sp38[2] = (temp_fv0f * (*((f32 *) inline_fn23(temp_v0)))) + (temp_ft0 * (*((f32 *) (((s8 *) temp_v0) + 0x20))));
  join_80266144:
  if (!((*((u16 *) (((s8 *) (((*((s16 *) (inline_fn2() + 4))) * 0x38) + (*((s32 *) (inline_fn2() + 0x30))))) + 4))) & 0x20))
  {
    D_8006A5B4 = 3;
    if (D_800458F0 != 0)
    {
      func_802401D0(&D_80075568, sp28, 1.0f);
    }
    else
    {
      func_802401D0(&D_8007558C, sp28, 1.0f);
    }
    if ((*((s32 *) (inline_fn() + 0x78))) != 0)
    {
      sp28[0] = *((f32 *) (((s8 *) (&D_8006A510)) + 0x80)); sp28[1] = *((f32 *) (((s8 *) (&D_8006A510)) + 0x84)); sp28[2] = *((f32 *) (((s8 *) (&D_8006A510)) + 0x88));
    }
    goto block_18;
  }

  block_18:
  if (func_802A5EC4(sp28, sp38, &D_2179AC, 0, 0, 0) != 0)
  {
    func_8026B618(arg0, 1);
    func_8026B718(arg0, 0);
    temp_fv0 = *((f32 *) 0x20DEE0); D_80030E59 = 1;
    func_8022B114(3, temp_fv0, temp_fv0, 0);
    return;
  }

  if (func_80108B30() == 0)
  {
    func_80109DB4(1);
  }
  func_802A6548(&D_8007558C, 0x47);
  return;
}

