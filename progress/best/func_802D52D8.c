extern char D_80045930[];
extern s32 jtbl_21ACB0;
inline static char *inline_fn(int arg0, char *arg1)
{
  return arg0 + arg1;
}

void *func_802D52D8(void *arg0)
{
    s32 *__base_jtbl_21ACB0;
  char *__base_D_80045930;
  s32 temp_v1_2;
  u32 temp_v1;
  void *temp_a0;
  void *temp_a0_2;
  void *var_v0;
  do
  {
    __base_D_80045930 = (void *) (*((s32 *) (((s8 *) arg0) + 4))); temp_v1 = ((u32) __base_D_80045930) - 3;
    if (temp_v1 < 0x10U)
    {
      __base_jtbl_21ACB0 = &jtbl_21ACB0;
      return *((s32 *) inline_fn(temp_v1 * 4, __base_jtbl_21ACB0));
    }
  }
  while (0);
  __base_D_80045930 = D_80045930;
  temp_a0 = *((s32 **) (((s8 *) inline_fn((*((s32 *) (((s8 *) arg0) + 4))) * 0x14, __base_D_80045930)) + 8));
  var_v0 = arg0 + 8;
  if (temp_a0 != NULL)
  {
    if ((*((s32 *) (((s8 *) (*((s32 **) (((s8 *) temp_a0) + 0x88)))) + 0x18))) == 1)
    {
      temp_a0_2 = *((s32 **) (((s8 *) temp_a0) + 0x6C));
      temp_v1_2 = *((s32 *) (((s8 *) temp_a0_2) + 0x44));
      if (temp_v1_2 & 0x10)
      {
        *((s32 *) (((s8 *) temp_a0_2) + 0x44)) = (s32) (temp_v1_2 ^ 0x10);
      }
    }
    var_v0 = arg0 + 8;
  }
  return var_v0;
}

