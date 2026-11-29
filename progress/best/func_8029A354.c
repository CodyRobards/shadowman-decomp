extern f32 func_8022EC3C(f32);
extern void func_8025DD7C(void *, s32, s32, s32);
extern s32 func_80296738(s32);
extern s32 func_802968C0(s32, s32);
extern u8 D_8007DB78[];
void func_8029A354(u8 *arg0)
{
  u8 *__base_D_8007DB78;
  u8 sp[152];
  f32 temp_fv1;
  f32 temp_fv0;
  s32 temp_v0;
  char temp_v0_2;
  s32 var_v1;
  *((f32 *) (arg0 + 4)) = (*((f32 *) (arg0 + 4))) + (*((f32 *) (arg0 + 0x1C)));
  *((f32 *) (arg0 + 0x1C)) = (*((f32 *) (arg0 + 0x1C))) + ((func_8022EC3C(*((f32 *) 0x215A94)) + (*((f32 *) 0x215A98))) * (*((f32 *) ((__base_D_8007DB78 = D_8007DB78) + 0x14))));
  do
  {
    temp_fv1 = *((f32 *) (arg0 + 0x4C));
    *((f32 *) (arg0 + 0x28)) = (*((f32 *) (arg0 + 0x28))) + ((*((f32 *) (__base_D_8007DB78 + 0x14))) * (*((f32 *) 0x215A9C)));
    if (temp_fv1 > 0.0f)
    {
      *((f32 *) (arg0 + 0x4C)) = temp_fv1 - ((*((f32 *) (__base_D_8007DB78 + 0x14))) * (*((f32 *) 0x215AA0)));
    }
    temp_fv0 = (*((f32 *) (arg0 + 0x54))) - (*((f32 *) (__base_D_8007DB78 + 0x14)));
    *((f32 *) (arg0 + 0x54)) = temp_fv0;
    do
    {
      if (temp_fv0 <= 0.0f)
      {
        *((f32 *) (arg0 + 0x54)) = 0.0f;
      }
    }
    while (0);
    temp_v0 = func_802968C0(3, 0);
    if (temp_v0 != 0)
    {
      temp_v0_2 = func_80296738(8);
      if (temp_v0_2 != 0)
      {
        do { *((s32 *) (sp + 0x34)) = *((s32 *) (arg0 + 0));
        *((f32 *) (sp + 0x38)) = *((f32 *) (arg0 + 4));
        *((s32 *) (sp + 0x3C)) = *((s32 *) (arg0 + 8));
        *((s32 *) (sp + 0x74)) = temp_v0;
        *((s32 *) (sp + 0x28)) = *((s32 *) (arg0 + 0x24));
        *((f32 *) (sp + 0x2C)) = *((f32 *) (arg0 + 0x28));
        *((s32 *) (sp + 0x30)) = *((s32 *) (arg0 + 0x2C)); } while (0);
        *((s32 *) (sp + 0x7C)) = 0;
        *((s32 *) (sp + 0x78)) = 0;
        *((f32 *) (sp + 0x40)) = *((f32 *) (arg0 + 0x4C));
        {
          f32 t = ((*((f32 *) (arg0 + 0x4C))) / (*((f32 *) (arg0 + 0x54)))) * (*((f32 *) 0x215AA4));
          f32 lim = *((f32 *) 0x215AA8);
          if (!(lim <= t))
          {
            var_v1 = (s32) t;
          }
          else
          {
            var_v1 = ((s32) (t - lim)) | 0x80000000;
          }
        }
        *((s32 *) (sp + 0xA0)) = var_v1;
        func_8025DD7C(sp + 0x10, 0, 6, -1);
      }
    }
  }
  while (0);
}
