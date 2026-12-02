s16 func_80221120();
s32 func_80221614(u8 *, s16, s16, s32, s32, s32, s32, s32);
void func_8022117C(u8 *arg0, s32 arg1, u8 *arg2, s16 arg3, s32 arg4, u8 arg5, u8 arg6, u8 arg7)
{
  
  s32 temp_a3_2;
  u8 temp_v0;
  s32 var_s1;
  short var_s0;
  
  u8 temp_a3;
  int temp;
  var_s0 = ((u32) (0x140 - func_80221120())) >> 1;
  do
  {
    var_s1 = arg1 - 1;
  }
  while (0);
  if (arg1 != 0)
  {
    for (;;)
    {
      do { do { do { temp_a3 = *arg2; } while (0); } while (0); } while (0);
      do { temp_v0 = temp_a3; } while (0);
      do { arg2 += 1; } while (0);
      if (temp_v0 != 0)
      {
        temp_a3_2 = (short) (temp_a3 - 0x20);
        if (temp_v0 == 0xA)
        {
          var_s0 = ((u32) (0x140 - func_80221120(arg0, var_s1, arg2, temp_a3_2))) >> 1;
          arg3 += ((*arg0) & 0x7F) + 0xFFFE;
        }
        else
        {
          temp = arg7 & 0xFF;
          var_s0 += func_80221614(arg0, (s16) var_s0, arg3, temp_a3_2 & 0xFF, (arg4 & 0xFF) & 0xFF, arg5 & 0xFF, arg6 & 0xFF, temp);
        }
        do
        {
          var_s1 -= 1;
        }
        while (0);
        if (var_s1 != 0)
        {
          continue;
        }
      }
      break;
    }

  }
}

