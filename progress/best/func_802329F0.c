s32 func_8023193C(f32 *);
s32 func_80232908(void *);
s32 func_802D0B28(s32, s32, s32);
extern s32 D_8002D2B0;
extern s32 D_8002D2B4;
extern f32 D_8002D2BC;
extern s32 D_8005E9F0;
extern s32 D_8005EA14;
extern void *D_8005EA2C;
s32 func_802329F0(void *arg0_in, f32 arg1, u8 arg2)
{
  void *arg0;
  f32 sp10[4];
  f32 temp_ft0;
  f32 temp_fv0;
  f32 temp_fv0f;
  f32 temp_fv1f;
  s32 temp_v0;
  s32 var_v0;
  s32 var_v0_entry;
  arg0 = arg0_in;
  if ((!(arg2 & 1)) || ((temp_ft0 = arg1 * D_8002D2BC, temp_fv0f = (*((f32 *) (((char *) arg0) + 0))) - (*((f32 *) (((char *) D_8005EA2C) + 0))), temp_fv1f = (*((f32 *) (((char *) arg0) + 4))) - (*((f32 *) (((char *) D_8005EA2C) + 4))), temp_fv0 = (*((f32 *) (((char *) arg0) + 8))) - (*((f32 *) (((char *) D_8005EA2C) + 8))), var_v0_entry = 0, !((temp_ft0 * temp_ft0) < (((temp_fv0f * temp_fv0f) + (temp_fv1f * temp_fv1f)) + (temp_fv0 * temp_fv0))))))
  {
    if (arg2 & 2)
    {
      sp10[0] = *((f32 *) (((char *) arg0) + 0));
      {
        void *__fence_arg0;
        do
        {
          __fence_arg0 = arg0;
        }
        while (0);
        sp10[1] = *((f32 *) (((char *) __fence_arg0) + 4));
      }
      sp10[2] = *((f32 *) (((char *) arg0) + 8));
      sp10[3] = arg1;
      if (func_8023193C(sp10) & 1)
      {
        return 0;
      }
      if (((((arg2 & 4) == 0) || (D_8005E9F0 == 0)) || (D_8002D2B0 == 0)) || ((((var_v0 = 0, func_802D0B28(D_8005EA14, D_8002D2B4, 0) != 0)) && ((temp_v0 = func_80232908(arg0), var_v0 = 1, (*((s32 *) (D_8002D2B0 + (temp_v0 >> 3)))) == 0))) && ((var_v0 = 0, ((1 >> (temp_v0 & 7)) & 1) == 0))))
      {
 do { var_v0 = 1; } while (0);
      }
      return var_v0;
    }
    if (((((arg2 & 4) == 0) || (D_8005E9F0 == 0)) || (D_8002D2B0 == 0)) || ((((var_v0 = 0, func_802D0B28(D_8005EA14, D_8002D2B4, 0) != 0)) && ((temp_v0 = func_80232908(arg0), var_v0 = 1, (*((s32 *) (D_8002D2B0 + (temp_v0 >> 3)))) == 0))) && ((var_v0 = 0, ((1 >> (temp_v0 & 7)) & 1) == 0))))
    {
      var_v0 = 1;
    }
    return var_v0;
  }
  return var_v0;
}
