s32 text_delimiter_code(s32);
s16 get_next_text_word(s32 arg0, u8 *arg1, u8 *arg2, s16 *arg3)
{
  s16 var_s4;
  s16 var_s5;
  s32 temp_s2;
  
  
  u8 var_s0;
  var_s4 = (int) 0;
  var_s5 = 0;
  var_s0 = *arg1;
  arg1 += 1;
  if (var_s0 != 0)
  {
    for (;;)
    {
      temp_s2 = ((long) var_s0) & 0xFF;
      if (text_delimiter_code(temp_s2) == 0)
      {
        *arg2 = var_s0;
 do { arg2 += 1; } while (0);
        var_s5 += 1;
        do
        {
          var_s0 = *arg1;
          arg1 += 1; var_s4 += (*((u8 *) ((temp_s2 + arg0) - 0x1F))) + 1;
        }
        while (0);
        if (var_s0 != 0)
        {
          continue;
        }
      }
      break;
    }

  }
  *arg2 = 0;
  *arg3 = var_s5;
  return var_s4;
}

