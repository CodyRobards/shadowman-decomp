s32 func_80108BB4();
void *func_80119FE4();
void *func_80119480(void *input, s16 *arg1, u16 arg2, s32 arg3, void *arg4)
{
    s32 term, zero;
  volatile unsigned int sp20;
  volatile u64 sp28;
#define temp_s6 var_s6
  
  s32 temp_a3;
  s32 temp_s1;
  s32 temp_v1_2;
  s32 temp_v1_6;
  s32 var_a0;
  s32 var_a2;
  s32 var_s1;
  s32 var_s3;
  s32 var_s4_2;
  s32 var_s5;
  s32 var_s6;
  u32 temp_a1;
  u32 __repair_phase_temp_a1;
  u32 temp_v1;
  u32 temp_v1_5;
  void *temp_a0;
  void *temp_v0;

  void *header;
  void *var_v0;
  void *arg0 = input;
  var_s5 = arg2;

  sp20 = 0;
  if (var_s5 != 0)
  {
    header = arg4;
    do {
        {
          do
          {
              { long long phantom_wide = arg2; }
            *((s32 *) (((char *) header) + 0)) = (s32) (((*((s32 *) (((char *) arg0) + 0x2C))) & 0xFFFFFF) | 0x0B000000);
          }
          while (0);
        }
    } while (0);
    arg4 = arg4 + 8;
    *((s32 *) (((char *) header) + 4)) = func_80108BB4((*((s32 *) (((char *) (*((s32 **) (((char *) arg0) + 0x28)))) + 0x10))) + 8, *((s32 *) (((char *) arg0) + 0x2C)));
    var_a0 = 0; zero = sp20;
    temp_a1 = *((u32 *) (((char *) arg0) + 0x38));
    temp_v1 = *((u32 *) (((char *) arg0) + 0x20));
    if (temp_v1 < ((u32) (var_s5 + temp_a1)))
    {
      var_a0 = ((u32) (*((u32 *) (((char *) arg0) + 0x24)))) > 0U;
    }
    var_s1 = var_s5;
    if (var_a0 != 0)
    {
      var_s1 = temp_v1 - temp_a1;
    }
    temp_v1_2 = *((s32 *) (((char *) arg0) + 0x3C));
    if (temp_v1_2 != 0)
    {
      var_s6 = 0x10 - temp_v1_2;
    }
    else
    {
      var_s6 = 0;
    }
    var_a2 = var_s1 - var_s6;
    if (var_a2 < 0)
    {
      var_a2 = 0;
    }
    var_s3 = ((s32) (var_a2 + 0xF)) >> 4;
    temp_a3 = var_s3 * 9;
    if (var_a0 != 0)
    {
      arg4 = func_80119FE4(arg4, arg0, var_a2, temp_a3, (s32) (*arg1), 0, *((s32 *) (((char *) arg0) + 0x40)));
      if ((*((s32 *) (((char *) arg0) + 0x3C))) != 0)
      {
        *arg1 = ((u16) (*arg1)) + ((*((u16 *) (((char *) arg0) + 0x3E))) * 2);
      }
      else
      {
        *arg1 = ((u16) (*arg1)) + 0x20;
      }
      __repair_phase_temp_a1 = *((volatile u32 *) (((char *) arg0) + 0x1C));
      do
      {
        *((s32 *) (((char *) arg0) + 0x3C)) = (s32) ((*((volatile u32 *) (((char *) arg0) + 0x1C))) & 0xF);
      }
      while (0);
      *((s32 *) (((char *) arg0) + 0x44)) = (s32) ((*((s32 *) (((char *) (*((s32 **) (((char *) arg0) + 0x28)))) + 0))) + (((__repair_phase_temp_a1 >> 4) + 1) * 9));
      *((u32 *) (((char *) arg0) + 0x38)) = __repair_phase_temp_a1;
      __repair_phase_temp_a1 = *arg1;
      if (var_s1 < var_s5)
      {
        do
        {
          temp_v1 = ((1 + var_s3) << 5); temp_v1_2 = __repair_phase_temp_a1 + temp_v1;
          __repair_phase_temp_a1 += var_s1 * 2;
          do { temp_s6 = temp_v1_2 & (~0x1F); } while (0);
          term = *((u32 *) (((char *) arg0) + 0x24));
          var_s5 -= var_s1;
          if ((term != (-1U)) && ((var_s4_2 = term != 0) != 0))
          {
            *((u32 *) (((char *) arg0) + 0x24)) = (u32) (term - 1);
          }
          temp_v1_5 = (*((u32 *) (((char *) arg0) + 0x20))) - (*((u32 *) (((char *) arg0) + 0x1C)));
          var_s1 = var_s5;
          if (((u32) var_s5) >= temp_v1_5)
          {
            var_s1 = (s32) temp_v1_5;
          }
          term = (*((s32 *) (((char *) arg0) + 0x3C))) - 0x10;
          var_a2 = var_s1 + term;
          if (var_a2 < 0)
          {
            var_a2 = 0;
          }
          var_s3 = ((s32) (var_a2 + 0xF)) >> 4;
          do
          {
            arg4 = func_80119FE4(arg4, arg0, var_a2, var_s3 * 9, (s16) temp_s6, (s16)zero, (*((s32 *) (((char *) arg0) + 0x40))) | 2);
          }
          while (0);
          temp_v0 = arg4; arg4 += 8;
          *((s32 *) (((char *) temp_v0) + 0)) = (s32) (((temp_s6 + ((*((s32 *) (((char *) arg0) + 0x3C))) * 2)) & 0xFFFFFF) | 0x0A000000);
          *((s32 *) (((char *) temp_v0) + 4)) = (s32) ((__repair_phase_temp_a1 << 0x10) | ((var_s1 * 2) & 0xFFFF));

        }
        while (var_s1 < var_s5);
      }
      *((s32 *) (((char *) arg0) + 0x3C)) = (s32) ((var_s5 + (*((s32 *) (((char *) arg0) + 0x3C)))) & 0xF);
      *((u32 *) (((char *) arg0) + 0x38)) += var_s5;
      *((s32 *) (((char *) arg0) + 0x44)) += var_s3 * 9;
      return arg4;
    }
    temp_a0 = *((s32 **) (((char *) arg0) + 0x28));
    var_a0 = ((*((s32 *) (((char *) arg0) + 0x44))) + temp_a3) - ((*((s32 *) (((char *) temp_a0) + 0))) + (*((s32 *) (((char *) temp_a0) + 4))));
    temp_s1 = var_s3 * 0x10;
    if (var_a0 < 0)
    {
      var_a0 = 0;
    }
    var_s4_2 = (var_a0 / 9) * 0x10;
    temp_v1_6 = temp_s1 + var_s6;
    if (temp_v1_6 < var_s4_2)
    {
      var_s4_2 = temp_v1_6;
    }
    temp_a3 -= var_a0;
    if ((var_s4_2 - (var_s4_2 & 0xF)) < var_s5)
    {
      sp20 = 1;
      arg4 = func_80119FE4(arg4, arg0, temp_s1 - var_s4_2, temp_a3, (s32) (*arg1), 0, *((s32 *) (((char *) arg0) + 0x40)));
      if ((*((s32 *) (((char *) arg0) + 0x3C))) != 0)
      {
        *arg1 = ((u16) (*arg1)) + ((*((u16 *) (((char *) arg0) + 0x3E))) * 2);
      }
      else
      {
        *arg1 = ((u16) (*arg1)) + 0x20;
      }
      *((s32 *) (((char *) arg0) + 0x3C)) = (s32) ((var_s5 + (*((s32 *) (((char *) arg0) + 0x3C)))) & 0xF);
      *((u32 *) (((char *) arg0) + 0x38)) += var_s5;
      *((s32 *) (((char *) arg0) + 0x44)) += var_s3 * 9;
    }
    else
    {
      *((s32 *) (((char *) arg0) + 0x3C)) = 0;
      *((s32 *) (((char *) arg0) + 0x44)) += var_s3 * 9;
    }
    goto repair_exit;
  }
  block_40:
  ;

  ;
  return arg4;
repair_exit:
    var_v0 = arg4;
    if (var_s4_2 != 0)
    {
      *((s32 *) (((char *) arg0) + 0x3C)) = 0;
      if (sp20 != 0)
      {
        var_a2 = ((var_s6 + temp_s1) - var_s4_2) * 2;
      }
      else
      {
        var_a2 = 0;
      }
      header = arg4;
      arg4 += 8;
      *((s32 *) (((char *) header) + 0)) = (s32) (((var_a2 + (*arg1)) & 0xFFFFFF) | 0x02000000);
      *((s32 *) (((char *) header) + 4)) = (s32) (var_s4_2 * 2);
      goto block_40;
    }
    return var_v0;
}


