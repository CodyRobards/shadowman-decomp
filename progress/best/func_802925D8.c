s32 func_80103B98(s32 *);
s32 *func_801043F8(s32, s32, s32);
s32 func_80104C50(s32, s16);
s32 func_80104DE0(s32);
s32 func_80104EC4(s32 *, s32, u32, s32);
s32 func_8011C020(s32 *, s32 *, s32);
s32 func_80292830(s32, u32);
extern s32 D_2157EC;
extern s32 D_80036920;
extern s32 *D_80036944;
inline static int inline_fn(s32 arg0, s32 arg1)
{
  return arg0 & arg1;
}

s32 func_802925D8(s32 arg0, s16 arg1)
{
  s32 *__base_D_80036920;
  s32 *temp_v0_3;
  s32 *var_t0;
  s32 *var_t1;
  s32 temp_a0_2;
  s32 temp_a2;
  s32 temp_v0;
  s32 __repair_phase_temp_v0;
  s32 temp_v0_5;
  s32 temp_v1;
  s32 temp_v1_2;
  s32 var_a3;
  s32 var_s0;
  s32 var_t2;
  s32 var_t3;
  s32 var_v0;
  s32 __repair_phase_var_v0;
  u32 var_s1;
  void *temp_a0;
  u32 temp;
  temp_v0 = func_80104C50(arg0, arg1);
  var_v0 = 0;
  if (temp_v0 != 0)
  {
    __base_D_80036920 = &D_80036920;
    var_s0 = func_80104EC4(__base_D_80036920, 0x14, 1U, temp_v0);
    if (((var_s0 != 1) || (func_8011C020(__base_D_80036920, &D_2157EC, 4) != 0)) || ((*((s32 *) (((char *) __base_D_80036920) + 4))) != var_s0))
    {
      func_80104DE0(temp_v0);
      return 0;
    }
    *((u32 *) (((char *) __base_D_80036920) + 0x10)) = (u32) (*((u32 *) (((char *) __base_D_80036920) + 8)));
    temp_v0_3 = func_801043F8((*((u32 *) (((char *) __base_D_80036920) + 8))) * 0x34, 2, 0);
    D_80036944 = temp_v0_3;
    if (func_80104EC4(temp_v0_3, 0x34, *((u32 *) (((char *) __base_D_80036920) + 8)), temp_v0) != (*((u32 *) (((char *) __base_D_80036920) + 8))))
    {
      func_80104DE0(temp_v0);
      func_80103B98(D_80036944);
      D_80036944 = NULL;
      return 0;
    }
    func_80104DE0(temp_v0);
    temp_v0 = 0;
    if ((*((u32 *) (((char *) __base_D_80036920) + 8))) > temp_v0)
    {
      var_t1 = D_80036944;
      do
      {
        loop_9:
        var_t0 = var_t1;

        var_a3 = 0;
        var_t2 = 4;
        var_t3 = 0;
        loop_10:
        temp_v1 = *((s32 *) (((char *) var_t0) + 0x24));

        if (temp_v1 == (-1))
        {
          temp_a0 = (void *) (var_t2 + ((s32) var_t1));
          __repair_phase_temp_v0 = *((s32 *) (((char *) temp_a0) + 0x24));
          if (__repair_phase_temp_v0 != temp_v1)
          {
            var_t3 = 1;
            temp_a2 = 1 << var_a3;
            *((s32 *) (((char *) var_t0) + 0x24)) = __repair_phase_temp_v0;
            *((s32 *) (((char *) temp_a0) + 0x24)) = temp_v1;
            temp_v0_5 = *var_t1;
            temp_v1_2 = 1 << (var_a3 + 1);
            temp = (u32) inline_fn(temp_v0_5, temp_v1_2);
            *var_t1 = ((temp_v0_5 & (~(temp_v1_2 | temp_a2))) | (inline_fn(temp_v0_5, temp_a2) * 2)) | (temp >> 1);
          }
        }
        var_t2 += 4;
        var_a3 += 1;
        var_t0 += 1;
        if (var_a3 < 3)
        {
          goto loop_10;
        }
        if (var_t3 == 1)
        {
          goto loop_9;
        }
        var_t1 += 13;
        temp_v0 += 1;
      }
      while (temp_v0 < ((u32) (*((u32 *) (((char *) __base_D_80036920) + 8)))));
    }
    var_s1 = 0;
    if ((*((u32 *) (((char *) __base_D_80036920) + 8))) != 0)
    {
      do
      {
        var_s0 = 0;
        loop_19:
        temp_a0_2 = *((s32 *) (((char *) (((var_s1 * 0x34) + D_80036944) + (var_s0 * 4))) + 0x24));

        do
        {
          if (temp_a0_2 != (-1))
          {
            func_80292830(temp_a0_2, var_s1);
          }
        }
        while (0);
        var_s0 += 1;
        if (var_s0 < 4)
        {
          goto loop_19;
        }
        var_s1 += 1;
      }
      while (var_s1 < ((u32) (*((u32 *) (((char *) __base_D_80036920) + 8)))));
    }
    __repair_phase_var_v0 = 1;
    return __repair_phase_var_v0;
  }
  return var_v0;
}

