extern s16 func_80221990(void *, u8 *, s32 *, s16 *);
extern void func_8011BFB0(u8 *, s32 *);
extern void func_80221CE8(void *, u8 *, s16, s16, s32, s32, f32, f32);
void func_80221A50(void *arg0, u8 *arg1, s16 arg2, s16 arg3, u16 arg4_in, s32 arg5_in, f32 arg6, f32 arg7, s16 arg8)
{
  s32 arg5;
  u16 arg4;
  int arg8_flag;
  u8 sp20[0x1f0];
  s32 sp120;
  s16 sp220;
  s16 temp_v0;
  s16 var_s0 = 0;
  s16 var_s2 = arg3;
  s32 *sp224 = &sp120;
  u8 *var_s1 = sp20;
  u8 *var_s3 = arg1;
  u8 temp_a0;
  s32 var_s2_copy;
  arg5 = arg5_in;
  arg4_in = 0;
  arg4 = arg4_in;
  loop_1:
  temp_a0 = *var_s3;

  if (temp_a0 == 10)
  {
    if (var_s0 != 0)
    {
      func_80221CE8(arg0, sp20, arg2, var_s2, arg4, M2C_UNALIGNED32(arg5), arg6, arg7);
    }
    var_s0 = 0;
    var_s1 = sp20;
    var_s3++;
    var_s2 += (*((u8 *) (((char *) arg0) + 0))) & 0x7f;
    goto loop_1;
  }
  if (temp_a0 >= 11)
  {
    if (temp_a0 != 13)
    {
      if (!(temp_a0 != 32))
      {
        if (var_s0 != 0)
        {
          if (((var_s0 + (*((u8 *) (((char *) arg0) + 1)))) + 1) <= arg8)
          {
            *var_s1 = temp_a0;
            var_s1++;
            *var_s1 = 0; var_s0 += (*((u8 *) (((char *) arg0) + 1))) + 1;
          }
          else
          {
            do
            {
              var_s2_copy = var_s2;
              func_80221CE8(arg0, sp20, arg2, var_s2_copy, arg4, M2C_UNALIGNED32(arg5), arg6, arg7);
            }
            while (0);
            var_s1 = sp20; var_s0 = 0; var_s2 += (*((u8 *) (((char *) arg0) + 0))) & 0x7f;
          }
          var_s3++;
        }
        else
        {
          var_s3++;
        }
      }
      else
      {
        block_23:
        temp_v0 = func_80221990(arg0, var_s3, sp224, &sp220);

        do
        {
          arg8_flag = arg8 < var_s0; arg8_flag += temp_v0;
        }
        while (0);
        if (arg8_flag)
        {
          do
          {
            func_80221CE8(arg0, sp20, arg2, var_s2, arg4, M2C_UNALIGNED32(arg5), arg6, arg7);
          }
          while (0);
          var_s0 = 0;
          var_s1 = sp20; var_s2 += (*((u8 *) (((char *) arg0) + 0))) & 0x7f;
        }
        func_8011BFB0(var_s1, sp224);
        var_s0 += temp_v0; var_s1 += sp220; var_s3 += sp220;
      }
    }
    else
    {
      goto block_10;
    }
    goto loop_1;
  }
  if (temp_a0 != 0)
  {
    goto block_23;
  }
  block_10:
  if (var_s0 != 0)
  {
    func_80221CE8(arg0, sp20, arg2, var_s2, arg4, M2C_UNALIGNED32(arg5), arg6, arg7);
  }

}

