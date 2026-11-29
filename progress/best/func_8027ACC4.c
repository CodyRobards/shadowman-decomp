s32 func_80113AD0();
f32 func_80236880(void *, void *);
void func_8023A0DC(f32, f32, f32, void *, void *);
void func_80270E0C(f32);
void func_802A1A98(void *, void *, void *, s32, f32, f32, s32);
s32 func_802A5EC4(f32 *, f32 *, s32 *, s32, s32, s32);
extern s32 D_217B6C;
extern void *D_8006A4FC;
extern s32 D_80075568;
extern void *D_8007AFF8;
inline static f32 *inline_fn(s8 *arg0, int arg1)
{
  return (f32 *) (arg0 + arg1);
}

void func_8027ACC4(f32 arg0, f32 arg1, f32 arg2)
{
  s32 __repair_entry_temp_v1;
  void *__repair_gptr0;
  f32 sp20[3];
  f32 sp30[3];
  f32 sp40[3];
  f32 sp50[3];
  f32 sp60[3];
  f32 temp_f0;
  f32 temp_f20;
  f32 temp_f20_2;
  f32 temp_f3;
  f32 temp_f5;
  f32 var_f5;
  s32 temp_v1;
  f32 temp;
  s8 *temp2;
  f32 temp3;
  func_80270E0C(*((f32 *) 0x2144D8));
  sp60[2] = 0;
  sp60[0] = 0.0f;
  temp = *((f32 *) 0x2144DC);
  sp60[1] = (*((f32 *) (((s8 *) D_8006A4FC) + 0x1C))) - temp;
  {
    func_8023A0DC(arg0, sp60[0], arg2, sp50, D_8006A4FC + 0x34);
  }
  __repair_gptr0 = D_8006A4FC;
  sp50[0] += *((f32 *) (((s8 *) __repair_gptr0) + 0x24));
  sp50[1] += (*((f32 *) (((s8 *) __repair_gptr0) + 0x28))) - arg1;
  temp_f5 = *((f32 *) 0x2144E0);
  sp40[0] = sp60[0];
  temp3 = *((f32 *) (((s8 *) __repair_gptr0) + 0x2C));
  sp50[2] += temp3;
  sp40[1] = sp60[0];
  sp40[2] = sp60[0];
  do
  {
    func_802A1A98(sp50, sp40, sp60, 0x14, temp_f5, temp_f5, 0);
  }
  while (0);
  temp2 = (s8 *) (&D_80075568);
  sp30[0] = *((f32 *) (temp2 + 0x24));
  sp30[1] = *((f32 *) (((s8 *) (&D_80075568)) + 0x28));
  sp30[2] = *((f32 *) (((s8 *) (&D_80075568)) + 0x2C));
  func_80113AD0();
  func_80113AD0();
  var_f5 = (*inline_fn((s8 *) D_8006A4FC, 0x1C)) - func_80236880(sp30, D_8006A4FC + 0x24);
  if (var_f5 < sp60[0])
  {
    var_f5 += *((f32 *) 0x2144E4);
  }
  temp_f0 = *((f32 *) 0x2144E8);
  if (temp_f0 < var_f5)
  {
    var_f5 -= temp_f0;
  }
  if ((*((f32 *) 0x2144EC)) < var_f5)
  {
    if (var_f5 < (*((f32 *) 0x2144F0)))
    {
      do { temp_f20 = (f32) ((func_80113AD0() % 20) + 1);
      __repair_entry_temp_v1 = temp_v1;
      temp_v1 = func_80113AD0() % 20;
      do { temp_f3 = *((f32 *) 0x2144F4);
      temp_f20_2 = temp_f20 - temp_f3;
      sp20[0] = ((*((f32 *) (((s8 *) (&D_80075568)) + 0x24))) - (*((f32 *) (((s8 *) D_8006A4FC) + 0x24)))) + temp_f20_2;
      sp20[1] = ((*((f32 *) (((s8 *) (&D_80075568)) + 0x28))) - (*((f32 *) (((s8 *) D_8006A4FC) + 0x28)))) + (((f32) (__repair_entry_temp_v1 + 1)) - temp_f3);
      sp20[2] = ((*((f32 *) (((s8 *) (&D_80075568)) + 0x2C))) - (*((f32 *) (((s8 *) D_8006A4FC) + 0x2C)))) - temp_f20_2; } while (0); } while (0);
    }
    else
    {
      goto block_8;
    }
  }
  else
  {
    block_8:
    func_8023A0DC(0.0f, 0.0f, 0xC3480000, sp20, D_8006A4FC + 0x34);

  }
  func_802A5EC4(sp50, sp20, &D_217B6C, 0, 1, (s32) (*((u8 *) (((s8 *) D_8007AFF8) + 0x40))));
  func_80270E0C(*((f32 *) 0x2144F8));
}

