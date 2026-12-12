s32 func_80113F30(void);
long long func_801176C0(s32);
extern u8 D_800276E0;
extern s32 D_A4500000;
s32 func_80113EA0(s32 arg0, s32 arg1)
{
  u8 *__base_D_800276E0;
  s32 var_s0;
  var_s0 = arg0;
  __base_D_800276E0 = (u8 *) (((u32) (&D_800276E0)) & 0xFFFC);
  if ((*__base_D_800276E0) != 0)
  {
    var_s0 -= 0x2000;
  }
  if (((arg0 + arg1) & 0x1FFF) == 0)
  {
    *__base_D_800276E0 = 1;
  }
  else
  {
    *__base_D_800276E0 = 0;
  }
  if (func_80113F30() == 0)
  {
    D_A4500000 = func_801176C0(var_s0);
    *((volatile s32 *) 0xA4500004) = arg1;
    return 0;
  }
  return -1;
}

