u8 *func_80118778(u8 *, s32);
extern u8 D_8002BF81[256];
extern u8 D_8002C090[256];
s32 func_8011C6D0(u8 *arg0, u8 **arg1, s32 arg2)
{
  s32 temp_v0;
  s32 temp_a1;
  s32 var_s1;
  s32 var_s2;
  s32 var_s4;
  s32 var_v0;
  s32 __repair_phase_var_v0;
  u8 *var_s0;
  u8 temp_v1;
  u8 temp_v1_2;
  u8 temp_v1_3;
  u8 var_a1;
  var_s0 = arg0; var_s2 = arg2; var_s4 = 1;
  if (D_8002BF81[*var_s0] & 0x20)
  {
    do
    {
      var_s0++;
    }
    while (D_8002BF81[*var_s0] & 0x20);
  }
  temp_v1 = *var_s0; var_v0 = 0;
  if (temp_v1)
  {
    if (temp_v1 == 0x2b)
    {
      var_s0++;
    }
    if ((*var_s0) == 0x2d)
    {
      var_s0++;
      var_s4 = -1;
    }
    var_s1 = 0;
    if (var_s2 == 0)
    {
      if (!((*var_s0) != 0x30))
      {
        var_s0++;
        temp_v1_2 = *var_s0;
        if ((temp_v1_2 == 0x78) || ((var_s2 = 8, temp_v1_2 == 0x58)))
        {
          var_s2 = 16;
          var_s0++;
        }
      }
      else
      {
        var_s2 = 10;
      }
    }
    if (*var_s0)
    {
      for (;;)
      {
        temp_v1_3 = *var_s0;
        if (D_8002BF81[temp_v1_3] & 0xE)
        {
          {
            var_a1 = temp_v1_3; temp_v1_3 = var_a1;
            var_s0++;
            if (((u32) (temp_v1_3 - 0x41)) < 0x1a)
            {
              var_a1 = temp_v1_3 + 0x20;
            }
            temp_v0 = func_80118778(&D_8002C090, var_a1 & 0xff);
          }
          if (temp_v0)
          {
            temp_a1 = (temp_v0 - ((s32) (&D_8002C090))) & 0xff;
            if (temp_a1 < var_s2)
            {
              if ((((s32) (0x7fffffff - temp_a1)) / var_s2) < var_s1)
              {
                var_v0 = 0x7fffffff;
                if (var_s4 != 1)
                {
                  return 0x7fffffff;
                }
                return var_v0;
              }
              var_s1 = var_s1 * var_s2; var_s1 += temp_a1;
              if ((*var_s0) == 0)
              {
                goto block_27;
              }
              continue;
            }
          }
          {
            u8 *__fence_var_s0;
            do
            {
              __fence_var_s0 = var_s0;
            }
            while (0);
            __fence_var_s0--;
          }
          goto block_27;
        }
        break;
      }

      goto block_27;
    }
    block_27:
    if (arg1)
    {
      *arg1 = var_s0;
    }

    __repair_phase_var_v0 = var_s1 * var_s4;
    return __repair_phase_var_v0;
  }
  return var_v0;
}

