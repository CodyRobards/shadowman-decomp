s32 func_80108B30();
s32 func_80109DB4(s32);
s32 func_80113AD0();
s32 func_8011BA20(s32 *, s32, s32);
s32 func_8022B114(s32, f32, f32, s32);
f32 func_8022EBE8(f32);
f32 func_8022EC3C(f32);
s32 func_8023E724(s32 *, s32, s32 *, f32 *);
s32 func_802401D0(s32 *, f32 *, s32);
s32 func_802645F0(s32, f32 *, f32 *);
s32 func_80265E80(f32 *, s32);
s32 func_802A1140(f32 *, f32 *, s32, f32, f32, s32, f32, s32, s32, s32, s32);
s32 func_802A1A98(f32 *, f32 *, s32 *, s32, f32, f32, s32);
s32 func_802A5EC4(f32 *, f32 *, s32 *, s32, s32, s32);
s32 func_802A6548(s32 *, s32);
extern s32 D_20DE50;
extern s32 D_21780C;
extern s32 D_80030E74;
extern s32 D_80030E80;
extern s32 D_800458F0;
extern void *D_8005EA2C;
extern s32 D_8006A510;
extern s32 D_8006A5B4;
extern s32 D_800752D0;
extern s32 D_80075518;
extern s32 D_80075568;
extern s32 D_8007558C;
extern s32 D_80075598;
extern s32 D_8007BB10;
extern s32 D_8007BDE8;
typedef struct 
{
  f32 x;
  f32 y;
  f32 z;
} F32x3;
inline static float inline_fn(f32 arg0, void *arg1, f32 arg2, void *arg3, int arg4)
{
  return (arg0 * (*((f32 *) (((s8 *) arg1) + 4)))) + (arg2 * (*((f32 *) (((s8 *) arg3) + arg4))));
}

void func_80264D30(s32 arg0)
{
  s32 sp30[3];
  f32 sp40[3];
  f32 sp50[3];
  f32 sp60[3];
  s32 sp70[3];
  s32 sp80[3];
  s32 sp90[3];
  s32 *var_a0;
  s32 var_a1;
  s32 var_f0;
  f32 temp_f20;
  f32 temp_f20_2;
  f32 temp_f20_3;
  f32 temp_f20_4;
  f32 temp_f20_5;
  f32 temp_f20_6;
  f32 temp_f21;
  f32 temp_f21_2;
  f32 temp_f22;
  f32 temp_f22_2;
  f32 temp_f23;
  f32 temp_f23_2;
  f32 temp_f24;
  f32 temp_f4;
  f32 temp_f9;
  f32 var_f9;
  s32 *var_v0;
  u32 var_s0;
  u32 var_s0_2;
  void *temp_v0;
  func_8011BA20(sp70, 0, 0xC);
  func_8011BA20(sp80, 0, 0xC);
  sp70[0] = *((f32 *) (((s8 *) (&D_80030E74)) + 0));
  sp70[1] = *((f32 *) (((s8 *) (&D_80030E74)) + 4));
  sp70[2] = *((f32 *) (((s8 *) (&D_80030E74)) + 8));
  sp80[0] = (unsigned long long) (*((f32 *) (((s8 *) (&D_80030E80)) + 0)));
  sp80[1] = *((f32 *) (((s8 *) (&D_80030E80)) + 4));
  sp80[2] = *((f32 *) (((s8 *) (&D_80030E80)) + 8));
  switch (arg0)
  {
    default:
      var_v0 = (s32 *) 0x80070000;
      break;

    case 0:
      *((F32x3 *) (&sp30[0])) = *((F32x3 *) (&sp70[0]));
      var_a1 = 9;
      func_8023E724(&D_80075518, var_a1, sp30, sp40);
      var_v0 = &D_800752D0;
      break;

    case 1:
      var_v0 = (s32 *) 0x80070000;
      *((F32x3 *) (&sp30[0])) = *((F32x3 *) (&sp80[0]));
      var_a1 = 0xD;
      func_8023E724(&D_80075518, var_a1, sp30, sp40);
      var_v0 = &D_800752D0;
      break;

  }

  temp_f20 = *((f32 *) 0x20DE5C);
  sp30[0] = 0;
  sp30[1] = 0;
  sp30[2] = temp_f20;
  if ((*var_v0) != 0)
  {
    f32 var_f9_arm;
    *((F32x3 *) (&sp40[0])) = *((F32x3 *) (((char *) D_8005EA2C) + 0x0));
    do
    {
      do
      {
        do
        {
          func_80265E80(sp40, arg0);
        }
        while (0);
      }
      while (0);
      var_f9_arm = (*((f32 *) (((s8 *) (&D_8007BB10)) + 8))) - sp40[2];
    }
    while (0);
    sp50[0] = (*((f32 *) (((s8 *) (&D_8007BB10)) + 0))) - sp40[0];
    sp50[1] = (*((f32 *) (((s8 *) (&D_8007BB10)) + 4))) - sp40[1];
    sp50[2] = var_f9;
  }
  else
    if ((*((s32 *) ((arg0 * 4) + (&D_8007BDE8)))) != 0)
  {
    do
    {
      do
      {
        func_802645F0(arg0, sp50, sp40);
      }
      while (0);
    }
    while (0);
    sp50[0] *= temp_f20;
    sp50[1] *= temp_f20;
    sp50[2] *= temp_f20;
  }
  else
  {
    temp_f9 = *((f32 *) (((s8 *) sp30) + 4));
    temp_v0 = (&D_80075598) + 4;
    temp_f4 = *((f32 *) (((s8 *) sp30) + 8));
    var_f9 = (temp_f9 * (*((f32 *) (((s8 *) temp_v0) + 0x1C)))) + (temp_f4 * (*((f32 *) (((s8 *) temp_v0) + 0x20))));
    sp50[0] = inline_fn(temp_f9, temp_v0, temp_f4, temp_v0, 8);
    sp50[1] = (temp_f9 * (*((f32 *) (((s8 *) temp_v0) + 0x10)))) + (temp_f4 * (*((f32 *) (((s8 *) temp_v0) + 0x14))));
    sp50[2] = var_f9;
  }
  if (!((*((u16 *) (((s8 *) (((*((s16 *) (((s8 *) (&D_80075518)) + 4))) * 0x38) + (*((s32 *) (((s8 *) (&D_80075518)) + 0x30))))) + 4))) & 0x20))
  {
    D_8006A5B4 = 3;
    if (D_800458F0 != 0)
    {
      var_a0 = &D_80075568;
      func_802401D0(var_a0, sp40, 0x3F800000);
    }
    else
    {
      var_a0 = &D_8007558C;
      func_802401D0(var_a0, sp40, 0x3F800000);
    }
    if ((*((s32 *) (((s8 *) (&D_8006A510)) + 0x78))) != 0)
    {
      sp40[0] = *((f32 *) (((s8 *) (&D_8006A510)) + 0x80));
      sp40[1] = *((f32 *) (((s8 *) (&D_8006A510)) + 0x84));
      sp40[2] = *((f32 *) (((s8 *) (&D_8006A510)) + 0x88));
    }
  }
  if (func_802A5EC4(sp40, sp50, &D_21780C, 0, 0, 0) == 0)
  {
    if (func_80108B30() == 0)
    {
      func_80109DB4(1);
    }
  }
  else
  {
    sp90[0] = *((s32 *) (((s8 *) (&D_20DE50)) + 0));
    sp90[1] = *((s32 *) (((s8 *) (&D_20DE50)) + 4));
    sp90[2] = *((s32 *) (((s8 *) (&D_20DE50)) + 8));
    if (arg0 != 0)
    {
      if (arg0 != 1)
      {
      }
      else
      {
        var_f0 = *((s32 *) 0x20DE64);
        sp90[0] = 0;
        goto block_26;
      }
    }
    else
    {
      var_f0 = *((s32 *) 0x20DE60);
      sp90[0] = 0;
      block_26:
      sp90[2] = 0;

      sp90[1] = var_f0;
    }
    temp_f23 = *((f32 *) 0x20DE68);
    temp_f22 = *((f32 *) 0x20DE6C);
    func_802A1A98(sp40, sp50, sp90, 0x14, *((f32 *) 0x20DE70), *((f32 *) 0x20DE74), 0);
    func_802A6548(&D_8007558C, 0x17);
    var_s0 = 0;
    do
    {
      sp60[0] = sp50[0] * (func_8022EC3C(temp_f23) + temp_f22);
      sp60[1] = sp50[1] * (func_8022EC3C(temp_f23) + temp_f22);
      sp60[2] = sp50[2] * (func_8022EC3C(temp_f23) + temp_f22);
      temp_f20_2 = func_8022EC3C(*((f32 *) 0x20DE78)) + (*((f32 *) 0x20DE7C));
      var_s0 += 1;
      temp_f21 = func_8022EC3C(*((f32 *) 0x20DE80)) + (*((f32 *) 0x20DE84));
      func_802A1140(sp40, sp60, 0x3F75C28F, temp_f20_2, temp_f21, 0x1C, (f32) (func_80113AD0() % 3), 0x50, 0x50, 0x50, 0);
    }
    while (var_s0 < 4U);
    var_s0_2 = 0;
    temp_f24 = *((f32 *) 0x20DE88);
    temp_f22_2 = *((f32 *) 0x20DE8C);
    temp_f23_2 = *((f32 *) 0x20DE90);
    do
    {
      temp_f20_3 = func_8022EC3C(temp_f24);
      sp60[0] = (sp50[0] * (temp_f20_3 + temp_f23_2)) + func_8022EBE8(temp_f22_2);
      temp_f20_4 = func_8022EBE8(temp_f24);
      sp60[1] = (sp50[1] * (temp_f20_4 + temp_f23_2)) + func_8022EBE8(temp_f22_2);
      temp_f20_5 = func_8022EC3C(temp_f24);
      sp60[2] = (sp50[2] * (temp_f20_5 + temp_f23_2)) + func_8022EBE8(temp_f22_2);
      temp_f20_6 = func_8022EC3C(*((f32 *) 0x20DE94)) + (*((f32 *) 0x20DE98));
      var_s0_2 += 1;
      temp_f21_2 = func_8022EC3C(*((f32 *) 0x20DE9C)) + (*((f32 *) 0x20DEA0));
      func_802A1140(sp40, sp60, 0x3F70A3D7, temp_f20_6, temp_f21_2, 0x1C, (f32) (func_80113AD0() % 3), 0xB4, 0xB4, 0xB4, 0);
    }
    while (var_s0_2 < 0x14U);
    func_8022B114(3, temp_f22_2, temp_f22_2, 0);
  }
}

