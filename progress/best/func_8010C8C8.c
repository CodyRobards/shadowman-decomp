s32 func_8010C7A4(s32, s32 *);
s32 func_80240418(void *, f32 *, f32, s32);
s32 func_8029224C();
extern s32 D_80036944;
extern s32 D_8006A510;
inline static f32 inline_fn(int arg0)
{
  return *((f32 *) arg0);
}

s16 func_8010C8C8(void *arg0, f32 arg1)
{
    s32 *__base_D_8006A510;
  u8 sp10[0x8];
  u8 sp18[0x248];
  u8 sp268[0x18];
  f32 sp270[3];
  s32 *temp_s4;
  s32 *var_s0;
  f32 temp_fs0;
  f32 temp_fv0;
  f32 temp_fv0f;
  f32 temp_fv1;
  s32 temp_v0;
  
s32 __repair_phase_var_a0;
s32 __repair_phase___repair_phase_var_a0;
  s16 var_v0;
  
  
  u32 var_s1;
  u32 var_v0_2;
  void *temp_v1;
  void *var_v1;
  if (D_80036944 != 0)
  {
    var_s0 = sp18;
    temp_v0 = func_8029224C();
    temp_s4 = var_s0;
    __repair_phase_var_a0 = temp_v0;
    if (temp_v0 != 0)
    {
      var_v1 = (D_80036944 + ((temp_v0 * 0x34) - 0x34)) + 0xC;
      loop_3:
      temp_fv0f = (*((f32 *) (((char *) arg0) + 4))) - ((*((f32 *) (((char *) var_v1) + (-4)))) + inline_fn(0x101FD8));

      do
      {
        __repair_phase_var_a0 -= 1;
      }
      while (0);
      if (((inline_fn(0x101FDC) < temp_fv0f) && (temp_fv0f < inline_fn(0x101FE0))) && ((temp_fv1 = (*((f32 *) (((char *) arg0) + 0))) - (*((f32 *) (((char *) var_v1) + (-8)))), temp_fv0 = (*((f32 *) (((char *) arg0) + 8))) - (*((f32 *) (((char *) var_v1) + 0))), temp_fv1 = ((temp_fv1 * temp_fv1) + (temp_fv0f * temp_fv0f)) + (temp_fv0 * temp_fv0), temp_fv1 < (arg1 * arg1))))
      {
        var_v0_2 = var_s0 - temp_s4;
        if (((u32) sp268) >= ((u32) var_s0))
        {
          *((f32 *) (((char *) var_s0) + 0)) = temp_fv1;
          *((s16 *) (((char *) var_s0) + 4)) = __repair_phase_var_a0;
          var_s0 += 2;
          goto block_8;
        }
      }
      else
      {
        block_8:
        var_v1 -= 0x34;

        if (__repair_phase_var_a0 == 0)
        {
          goto block_9;
        }
        goto loop_3;
      }
    }
    else
    {
      block_9:
      var_v0_2 = var_s0 - temp_s4;

    }
    var_v0_2 = var_v0_2 >> 3;
    __repair_phase_var_a0 = var_v0_2 & 0xFFFF;
    if (__repair_phase_var_a0 != 0)
    {
      do { func_8010C7A4(__repair_phase_var_a0 - 1, sp10); } while (0);
      temp_fs0 = *((f32 *) 0x101FE4);
      __repair_phase___repair_phase_var_a0 = ((s32) temp_s4) | 4;
      for (;;) {
          temp_v1 = D_80036944 + ((*((s32 *) __repair_phase___repair_phase_var_a0)) * 0x34);

          sp270[0] = *((f32 *) (((char *) temp_v1) + 4));
          sp270[1] = (*((f32 *) (((char *) temp_v1) + 8))) + temp_fs0;
          sp270[2] = *((f32 *) (((char *) temp_v1) + 0xC));
          func_80240418(arg0, sp270, 1.0f, 3);
          var_v0_2 -= 1;
          __base_D_8006A510 = &D_8006A510;
          if ((*((s32 *) (((char *) (__base_D_8006A510)) + 0x78))) == 0)
          {
            var_v0 = *((s16 *) __repair_phase___repair_phase_var_a0);
            if (temp_v0 < var_v0)
            {
              return -1;
            }
            return var_v0;
          }
          __repair_phase___repair_phase_var_a0 += 8;
          if (!(var_v0_2 & 0xFFFF))
          {
            goto block_16;
          }
          continue;
          break;
      }
    }
    goto block_16;
  }
  block_16:
  var_v0 = -1;

  return var_v0;
}

