f64 func_8011B910(f64);
s32 func_80234B70();
s32 func_8023E724();
s32 func_802A1A98();
s32 func_802A5EC4();
extern char D_2177EC[];
extern void *D_8007AFF8;
void func_8010E590(void *arg0, void *arg1)
{
  f32 sp20[3];
  f32 sp30[3];
  s32 sp40[3];
  f32 sp50[3];
  f32 *var_a1;
  f32 temp_f3;
  f32 temp_f4;
  volatile unsigned short pad;
  f32 temp_f5;
  void *temp_v0;
  void *temp_v1;
  func_8023E724(*((s32 **) (((s8 *) D_8007AFF8) + 0x10C)), *((s32 *) (((s8 *) arg0) + 0x18)), arg0, sp20);
  temp_f3 = *((f32 *) (((s8 *) arg0) + 0xC));
  temp_v0 = ((*((s32 *) (((s8 *) arg0) + 0x18))) << 6) + (*((s32 *) (((s8 *) (*((s32 **) (((s8 *) D_8007AFF8) + 0x10C)))) + 0x40)));
  temp_v1 = arg0 + 0xC;
  temp_f4 = *((f32 *) (((s8 *) temp_v1) + 4));
  temp_f5 = *((f32 *) (((s8 *) temp_v1) + 8));
  sp30[1] = ((temp_f3 * (*((f32 *) (((s8 *) temp_v0) + 0xC)))) + (temp_f4 * (*((f32 *) (((s8 *) temp_v0) + 0x10))))) + (temp_f5 * (*((f32 *) (((s8 *) temp_v0) + 0x14))));
  sp30[2] = ((temp_f3 * (*((f32 *) (((s8 *) temp_v0) + 0x18)))) + (temp_f4 * (*((f32 *) (((s8 *) temp_v0) + 0x1C))))) + (temp_f5 * (*((f32 *) (((s8 *) temp_v0) + 0x20))));
  sp30[0] = ((temp_f3 * (*((f32 *) (((s8 *) temp_v0) + 0)))) + (temp_f4 * (*((f32 *) (((s8 *) temp_v0) + 4))))) + ((*((f32 *) (((s8 *) temp_v0) + 8))) * temp_f5);
  sp50[2] = (*((f32 *) (((s8 *) arg1) + 8))) - sp20[2];
  sp50[0] = (*((f32 *) (((s8 *) arg1) + 0))) - sp20[0];
  sp50[1] = (*((f32 *) (((s8 *) arg1) + 4))) - sp20[1];
  do
  {
    func_80234B70(sp50);
  }
  while (0);
  if (((f64) ((f32) func_8011B910((f64) ((*((f32 *) (((s8 *) arg0) + 0x1C))) * (*((f32 *) 0x1020D0)))))) <= fabs((f64) (((sp50[0] * sp30[0]) + (sp50[1] * sp30[1])) + (sp50[2] * sp30[2]))))
  {
    var_a1 = sp50;
    func_802A5EC4(sp20, var_a1, ((*((s32 *) (((s8 *) arg0) + 0x20))) << 5) + D_2177EC, 0, 1, (s32) (*((u8 *) (((s8 *) D_8007AFF8) + 0x40))));
  }
  else
  {
    var_a1 = sp30;
    func_802A5EC4(sp20, var_a1, ((*((s32 *) (((s8 *) arg0) + 0x20))) << 5) + D_2177EC, 0, 1, (s32) (*((u8 *) (((s8 *) D_8007AFF8) + 0x40))));
  }
  sp40[2] = 0;
  sp40[1] = *((f32 *) (((s8 *) arg0) + 0x24));
  sp40[0] = 0;
  if ((*((s32 *) (((s8 *) arg0) + 0x28))) != (-1))
  {
    if (!((*((f32 *) 0x1020D4)) <= (*((f32 *) (((s8 *) arg0) + 0x34)))))
    {
    }
    func_802A1A98(sp20, sp30, sp40, *((s32 *) (((s8 *) arg0) + 0x28)));
  }
}

