s32 func_80226F38(u8);
s32 func_80226F54(u8);
s32 func_80227024(u8);
void func_80227064(void)
{
  s32 arg2;
  s32 unset_a0;
  s32 unset_a1;
  s32 unset_a2;
  s32 sp10;
  s32 *spD8;
  volatile unsigned char spDC;
  s8 spE0;
  s8 spE1;
  s32 *spF4;
  s32 temp_v0;
  s32 temp_v1_3;
  long long var_s2;
  s32 var_v0;
  s32 var_v1;
  u32 temp_v1_4;
  u8 *temp_s3;
  u8 *var_s3;
  u8 *var_s4;
  u8 temp_a0;
  u8 temp_s0;
  u8 temp_s0_2;
  u8 temp_s1;
  u8 temp_s1_2;
  u8 temp_v1;
  u8 var_s1;
  temp_s3 = unset_a0;
  var_s4 = unset_a1;
  temp_s1 = *temp_s3;
  var_s3 = temp_s3 + 1;
  arg2 = unset_a2;
  if (temp_s1 != 0)
  {
    var_s1 = temp_s1;
  }
  else
  {
    var_s1 = 0;
  }
  if ((*var_s4) != 0)
  {
    spF4 = &sp10;
    loop_5:
    if ((func_80227024(*var_s4) == 0) && ((temp_v0 = str_len(var_s4), var_v1 = temp_v0 - 1, temp_v0 > 0)))
    {
      loop_7:
      if (var_s1 != 0)
      {
        var_s4 += 1;
        if (var_s1 == (*var_s4))
        {
          var_s1 = *var_s3;
          var_s3 += 1;
          if (var_s1 != 0)
          {
          }
          var_v1 -= 1;
          if (var_v1 <= 0)
          {
            goto block_219;
          }
          goto loop_7;
        }
      }

    }
    else
    {
      temp_s0 = *var_s4;
      temp_a0 = temp_s0 & 0xFF;
      var_s4 += 1;
      if (temp_a0 != 0x25)
      {
        if (var_s1 != 0)
        {
          if (func_80226F54(temp_a0) != 0)
          {
            loop_16:
            if (func_80226F54(var_s1) != 0)
            {
              temp_s1_2 = *var_s3;
              var_s3 += 1;
              if (temp_s1_2 != 0)
              {
                var_s1 = temp_s1_2;
              }
              else
              {
                var_s1 = 0;
              }
              goto loop_16;
            }

            goto block_219;
          }
          if (var_s1 == (temp_s0 & 0xFF))
          {
            var_s1 = *var_s3;
            var_s3 += 1;
            if (var_s1 != 0)
            {
            }
            goto block_219;
          }
        }
      }
      else
      {
        if ((*var_s4) == 0x2A)
        {
          spDC = 0;
          var_s4 += 1;
        }
        else
        {
          spDC = 1;
        }
        var_s2 = 0;
        loop_28:
        if (func_80226F38(*var_s4) != 0)
        {
          temp_v1 = *var_s4;
          var_s4 += 1;
          var_s2 = ((var_s2 * 0xA) - 0x30) + temp_v1;
          goto loop_28;
        }

        if (var_s2 == 0)
        {
        }
        spE1 = 0;
        spE0 = 0;
        loop_40:
        if ((((((*var_s4) != 0x68) && ((*var_s4) != 0x6C)) && ((*var_s4) != 0x4C)) && ((*var_s4) != 0x61)) && ((*var_s4) != 0x71))
        {
          if ((*var_s4) != 0)
          {
            spD8 = spF4;
            temp_s0_2 = *var_s4;
            var_v0 = temp_s0_2 & 0xFF;
            temp_v1_3 = var_v0;
            var_s4 += 1;
            if ((temp_v1_3 != 0x5B) && (temp_v1_3 != 0x63))
            {
              var_v0 = temp_s0_2 & 0xFF;
              if (temp_v1_3 != 0x6E)
              {
                loop_49:
                var_v0 = temp_s0_2 & 0xFF;

                if (func_80226F54(var_s1) != 0)
                {
                  var_s1 = *var_s3;
                  var_s3 += 1;
                  if (var_s1 != 0)
                  {
                  }
                  goto loop_49;
                }
              }
            }
            else
            {
              var_v0 = temp_s0_2 & 0xFF;
            }
            if (((u32) (var_v0 - 0x25)) < 0x54U)
            {
              return;
            }
            block_219:
            if ((*var_s4) == 0)
            {
            }
            else
            {
              goto loop_5;
            }

          }
        }
        else
        {
          temp_v1_4 = (*var_s4) - 0x4C;
          var_s4 += 1;
          if (temp_v1_4 < 0x26U)
          {
 do { return; } while (0);
          }
          goto loop_40;
        }

      }
    }

  }
}
