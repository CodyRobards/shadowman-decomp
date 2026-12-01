u32 func_8026D7D0(u8 *arg0)
{
  s32 temp_a0;
  s32 temp_v0;
  s32 var_v0_2;
  u32 temp_v1;
  u32 var_a0;
  u32 var_a1;
  u32 var_a2;
  u32 var_a3;
  u8 *var_v0;
  s32 var_v1;
  temp_v0 = str_len(arg0);
  do
  {
    do
    {
      do
      {
        var_a1 = (temp_v0 << 0xD) | temp_v0;
      }
      while (0);
    }
    while (0);
  }
  while (0);
  var_a3 = 0;
  var_a0 = 0;
  if (temp_v0 != 0)
  {
    var_v0 = arg0;
    do
    {
      var_v1 = arg0[var_a3];
      if ((((var_v1 >= 0x30U) && (((u32) (var_v1 - 0x3A)) >= 7U)) && (((u32) (var_v1 - 0x5B)) >= 6U)) && (var_v1 < 0x7BU))
      {
        if (((u32) (var_v1 - 0x61)) < 0x1AU)
        {
          var_v1 &= 0xDF;
        }
        var_a0 ^= var_v1 << (var_a3 & 7);
        var_a0 ^= var_a1;
        temp_v1 = (var_v1 + var_a3) & 7;
        var_a2 = 0;
        if (temp_v1 != 0)
        {
          var_v0_2 = var_a0 & 0x80000000;
          __repair_rows:
          {
            temp_a0 = var_a0 * 2;
            if (var_v0_2 != 0)
            {
              var_a0 = temp_a0 | 1;
            }
            else
            {
 do { var_a0 = temp_a0 & (~1); } while (0);
            }
            if (var_a1 & 1)
            {
              var_a1 = (var_a1 >> 1) | 0x80000000;
            }
            else
            {
              var_a1 = (var_a1 >> 1) & 0x7FFFFFFF;
            }
            var_a2 += 1;
            var_v0_2 = var_a0 & 0x80000000;
          }

          if (var_a2 < temp_v1)
          {
            do
            {
              goto __repair_rows;
            }
            while (0);
          }
        }
      }
      var_a3 += 1;
      var_v0 = &arg0[var_a3];
    }
    while (var_a3 < ((u32) temp_v0));
  }
  return var_a0;
}
