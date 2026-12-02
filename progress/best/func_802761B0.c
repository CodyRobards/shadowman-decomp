s32 func_80240418(void *, f32 *, f32, s32);
s32 func_80270238(s32, s32 *);
s32 func_8029224C();
extern s32 D_80036944;
extern s32 D_8006A510;
s16 func_802761B0(void *arg0, f32 arg1)
{
  s32 sp10;
  s32 sp18;
  s32 sp268;
  f32 sp270[3];
  s32 *temp_s4;
  s32 *var_s0;
  f32 temp_fs0;
  f32 temp_fv0;
  f32 temp_fv1;
  f32 temp_fv1_2;
  f32 temp_fv1f;
  s32 temp_v0;
  s16 var_a0;
  s16 var_v0;
  s32 temp_a0;
  s32 var_s0_2;
  u32 var_s1;
  u32 var_v0_2;
  void *temp_v1;
  void *var_v1;
  if (D_80036944 != 0)
  {
    var_s0 = &sp18;
    temp_v0 = func_8029224C();
    do
    {
      var_v0 = temp_v0;
    }
    while (0);
    temp_s4 = var_s0;
    if (temp_v0 != 0)
    {
      var_v1 = (D_80036944 + ((temp_v0 * 0x34) - 0x34)) + 0xC;
      loop_3:
      temp_fv1f = ((*((f32 *) (((char *) arg0) + 4))) - (*((f32 *) (((char *) var_v1) + (-4))))) + (*((f32 *) 0x214294));

      do
      {
        var_v0 -= 1;
      }
      while (0);
      if ((((*((f32 *) 0x214298)) < temp_fv1f) && (temp_fv1f < (*((f32 *) 0x21429C)))) && ((temp_fv1 = (*((f32 *) (((char *) arg0) + 0))) - (*((f32 *) (((char *) var_v1) + (-8)))), temp_fv0 = (*((f32 *) (((char *) arg0) + 8))) - (*((f32 *) (((char *) var_v1) + 0))), temp_fv1_2 = ((temp_fv1 * temp_fv1) + (temp_fv1f * temp_fv1f)) + (temp_fv0 * temp_fv0), temp_fv1_2 < (arg1 * arg1))))
      {
        var_v0_2 = var_s0 - temp_s4;
        if (((u32) (&sp268)) >= ((u32) var_s0))
        {
          *((f32 *) (((char *) var_s0) + 0)) = temp_fv1_2;
          do
          {
            *((s16 *) (((char *) var_s0) + 4)) = var_v0;
          }
          while (0);
          var_s0 += 2;
          goto block_8;
        }
      }
      else
      {
        block_8:
        var_v1 -= 0x34;

        if (var_v0 == 0)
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
    var_s1 = var_v0_2 >> 3;
    temp_a0 = var_s1 & 0xFFFF;
    if (temp_a0 != 0)
    {
      do
      {
        func_80270238(temp_a0 - 1, &sp10);
      }
      while (0);
      temp_fs0 = *((f32 *) 0x2142A0);
      var_s0_2 = ((s32) temp_s4) | 4;
      for (;;)
      {
        temp_v1 = D_80036944 + ((*((s32 *) var_s0_2)) * 0x34);
        sp270[0] = *((f32 *) (((char *) temp_v1) + 4));
        sp270[1] = (*((f32 *) (((char *) temp_v1) + 8))) + temp_fs0;
        sp270[2] = *((f32 *) (((char *) temp_v1) + 0xC));
        func_80240418(arg0, sp270, 10.0f, 3);
        var_s1 -= 1;
        if ((*((s32 *) (((char *) (&D_8006A510)) + 0x78))) == 0)
        {
          var_v0 = *((s16 *) var_s0_2);
          if (temp_v0 < var_v0)
          {
            return -1;
          }
          return var_v0;
        }
        var_s0_2 += 8;
        if (!(var_s1 & 0xFFFF))
        {
 do { goto block_16; } while (0);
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
