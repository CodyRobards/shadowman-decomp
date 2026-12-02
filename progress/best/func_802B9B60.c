extern f32 D_217EB8[];
s32 func_80113AD0();
f32 func_8022EBE8(f32);
f32 func_8022EC3C(f32);
void func_80299D50(s32, f32 *, f32 *, f32, f32, s32);
void func_802A1140(f32 *, f32 *, f32, f32, f32, s32, f32, s32, s32, s32, s32);
void func_802B9B60(s32 arg0, volatile unsigned int arg1, void *arg2)
{
  f32 sp30[3];
  f32 sp40;
  f32 sp44;
  f32 sp48;
  u8 pad[8];
  f32 temp_fs0;
  f32 temp_fs0_2;
  f32 temp_fs0f;
  f32 temp_fs0f_2;
  f32 temp_fs1;
  f32 temp_fs1_2;
  f32 temp_fs1f;
  s32 temp_ret;
  s32 temp_ret_2;
  u32 var_s0;
  u32 var_s0_2;
  var_s0 = 0;
  (void) (&temp_fs0f);
  temp_fs0f = *((f32 *) 0x217EC4);
  temp_fs1 = *((f32 *) 0x217EC8);
  sp40 = D_217EB8[0];
  sp44 = D_217EB8[1];
  sp48 = D_217EB8[2];
  do
  {
    temp_ret = func_80113AD0();
    if ((temp_ret % 10) >= 8)
    {
      sp30[0] = (*((f32 *) (((s8 *) arg2) + 0x24))) + func_8022EBE8(temp_fs0f);
      sp30[1] = (*((f32 *) (((s8 *) arg2) + 0x28))) + func_8022EBE8(temp_fs0f);
      sp30[2] = (*((f32 *) (((s8 *) arg2) + 0x2C))) + func_8022EBE8(temp_fs0f);
      temp_fs0 = func_8022EC3C(temp_fs1) + ((long) temp_fs1);
      func_80299D50(0x2D, sp30, &sp40, temp_fs0, func_8022EC3C(*((f32 *) 0x217ECC)) + (*((f32 *) 0x217ED0)), 1);
    }
    var_s0 += 1;
  }
  while (var_s0 < 6U);
  var_s0_2 = 0;
  temp_fs1_2 = *((f32 *) 0x217ED4);
  temp_fs1f = *((f32 *) 0x217ED8);
  do
  {
    temp_ret_2 = func_80113AD0();
    if ((temp_ret_2 % 10) >= 7)
    {
      sp30[0] = (*((f32 *) (((s8 *) arg2) + 0x24))) + func_8022EBE8(temp_fs1_2);
      sp30[1] = (*((f32 *) (((s8 *) arg2) + 0x28))) + func_8022EBE8(temp_fs1_2);
      sp30[2] = (*((f32 *) (((s8 *) arg2) + 0x2C))) + func_8022EBE8(temp_fs1_2);
      sp40 = func_8022EBE8(temp_fs1f);
      sp44 = func_8022EBE8(temp_fs1f);
      sp48 = func_8022EBE8(temp_fs1f);
      temp_fs0_2 = func_8022EC3C(*((f32 *) 0x217EDC)) + (*((f32 *) 0x217EE0));
      temp_fs0f_2 = func_8022EBE8(temp_fs1_2) + (*((f32 *) 0x217EE4));
      func_802A1140(sp30, &sp40, 0.95f, temp_fs0_2, temp_fs0f_2, 0x1C, (f32) (func_80113AD0() % 3), 0, 0, 0, 1);
    }
    var_s0_2 += 1;
  }
  while (var_s0_2 < 8U);
}

