f32 func_801132A0(f32);
s32 func_8011360C();
s32 func_8011365C();
f32 func_80113BE0(f32);
void func_80113790(s32 arg0, s16 *arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6)
{
  f32 sp10[4][4];
  f32 temp_fs0_3;
  char *var_s0;
  char *var_v1;
  u16 var_v0;
  s32 var_v1_2;
  s32 var_a0;
  s32 var_a1;
  f32 temp_fv1f;
  f32 temp_fs0;
  f32 temp_fs0_2;
  f32 temp_fv0;
  f32 temp_fv0f;
  f32 var_sum;
  f32 var_sum2;
  f32 temp;
  var_s0 = &sp10[0][0];
  func_8011360C(var_s0);
  temp_fs0 = (arg2 * (*((f32 *) 0x102470))) * (*((f32 *) 0x102474));
  temp_fs0_2 = func_801132A0(temp_fs0);
  temp_fs0_3 = temp_fs0_2 / func_80113BE0(temp_fs0);
  var_sum = arg4 + arg5;
  temp_fv1f = arg4 - arg5;
  sp10[0][0] = temp_fs0_3 / arg3;
  sp10[1][1] = temp_fs0_3;
  sp10[3][3] = 0;
  sp10[2][3] = *((f32 *) 0x102478);
  temp = ((2.0f * arg4) * arg5) / temp_fv1f;
  sp10[2][2] = var_sum / temp_fv1f;
  sp10[3][2] = temp;
  var_a1 = 0;
  do
  {
    var_a0 = 0;
    var_v1 = var_s0;
    loop_2:
    var_a0 += 1;

    *((f32 *) var_v1) *= arg6;
    var_v1 = var_v1 + 4;
    if (var_a0 < 4)
    {
      goto loop_2;
    }
    var_a1 += 1;
    var_s0 += 0x10;
  }
  while (var_a1 < 4);
  if (arg1 != NULL)
  {
    var_sum2 = arg4 + arg5;
    var_v0 = 0xFFFF;
    if (!(var_sum2 <= (*((f32 *) 0x10247C))))
    {
      temp_fv0f = *((f32 *) 0x102484);
      temp_fv0 = (*((f32 *) 0x102480)) / var_sum2;
      if (temp_fv0f <= temp_fv0)
      {
 do { goto or_arm; } while (0);
      }
      var_v1_2 = (s32) temp_fv0;
      *arg1 = var_v1_2;
      goto check_zero;
      or_arm:
      var_v1_2 = ((s32) (temp_fv0 - temp_fv0f)) | 0x80000000;

      *arg1 = ((s32) (temp_fv0 - temp_fv0f)) | 0x80000000;
      check_zero:
      if (!(var_v1_2 & 0xFFFF))
      {
        var_v0 = 1;
        goto block_13;
      }

    }
    else
    {
      block_13:
      *arg1 = var_v0;

    }
  }
  func_8011365C(&sp10[0][0], arg0);
}
