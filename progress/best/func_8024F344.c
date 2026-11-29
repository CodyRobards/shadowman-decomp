s32 func_80109318(s32, void *, s32);
f32 func_80236880(s32 *, void *);
s32 func_8026E2F4(s32);
extern s32 D_8005EA0C;
extern s32 D_80074BB0;
extern s32 D_8007558C;
extern u8 D_8007AFE0;
volatile unsigned char func_8024F344(void *arg0_in)
{
  void * arg0;
  s32 var_a0;
  f32 temp_fv0;
  f32 var_fv0f;
  f32 var_fv0f_2;
  void *temp_a1;
  void *temp_s0;
  void *temp_s1;
  void *var_a1;
  temp_s1 = *((void **) (((char *) arg0) + 8));
  temp_a1 = *((void **) (((char *) arg0) + 0xC));
  arg0 = arg0_in;
  temp_s0 = *((void **) (((char *) temp_s1) + 0x6C));
  *((s32 *) (((char *) temp_s0) + 0xC)) = (s32) (*((f32 *) (((char *) temp_a1) + 0x14)));
  if (((*((s32 *) (((char *) temp_s0) + 0))) == 0) && ((((D_80074BB0 != 0x13) && (D_80074BB0 != 3)) || (D_8005EA0C != 0x10)) || (D_8007AFE0 == 0)))
  {
    *((f32 *) (((char *) temp_s0) + 4)) = (f32) (*((f32 *) (((char *) temp_s1) + 0x1C)));
    *((s32 *) (((char *) temp_s0) + 0)) = 2;
    if ((*((s16 *) (((char *) arg0) + 0x14))) != 0x170)
    {
      if ((*((u8 *) (((char *) temp_a1) + 0x28))) == 3)
      {
        var_a0 = 0x14C;
        goto block_16;
      }
      if (D_80074BB0 != 3)
      {
        if (D_80074BB0 < 4)
        {
          var_a0 = 0x155;
          if (D_80074BB0 != 1)
          {
            var_a1 = temp_s1 + 0x24;
          }
          else
          {
            goto block_14;
          }
        }
        else
        {
          if ((D_80074BB0 == 0x11) || ((var_a0 = 0x155, D_80074BB0 == 0x13)))
          {
            goto block_14;
          }
          goto block_16;
        }
      }
      else
      {
        block_14:
        var_a0 = 0x1C4;

        if ((*((u8 *) (((char *) temp_a1) + 0x28))) != 2)
        {
          var_a0 = 0x168;
        }
        block_16:
        var_a1 = temp_s1 + 0x24;

      }
      func_80109318(var_a0, var_a1, 0);
    }
    var_fv0f = func_80236880(&D_8007558C, temp_s1 + 0x24) - (*((f32 *) (((char *) temp_s0) + 4)));
    if (var_fv0f < 0.0f)
    {
      var_fv0f += *((f32 *) 0x2030F4);
    }
    temp_fv0 = *((f32 *) 0x2030F8);
    if (temp_fv0 < var_fv0f)
    {
      var_fv0f -= temp_fv0;
    }
    var_fv0f_2 = var_fv0f - (*((f32 *) 0x2030FC));
    if ((*((s16 *) (((char *) arg0) + 0x14))) == 0x32)
    {
      var_fv0f_2 += *((f32 *) 0x203100);
    }
    *((s32 *) (((char *) temp_s0) + 0)) = 2;
    *((s32 *) (((char *) temp_s0) + 8)) = 0;
    if (var_fv0f_2 < 0.0f)
    {
      *((s32 *) (((char *) temp_s0) + 8)) = 1;
    }
    if ((D_80074BB0 == 1) || (D_80074BB0 == 0x11))
    {
      if ((*((s32 *) (((char *) temp_s0) + 8))) != 0)
      {
        *((s32 *) (((char *) temp_s0) + 8)) = 0;
      }
      else
      {
        *((s32 *) (((char *) temp_s0) + 8)) = 1;
      }
    }
    if ((*((s16 *) (((char *) arg0) + 0x14))) == 0x170)
    {
      if (func_8026E2F4(0xA0) == 0)
      {
        *((s32 *) (((char *) temp_s0) + 0)) = 0;
        return;
      }
      func_80109318(0x168, temp_s1 + 0x24, 0);
    }
  }
}

