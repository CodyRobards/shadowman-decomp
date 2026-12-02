extern s32 D_8002D420;
extern void *D_8004EC88;
extern void *D_8004EC8C;
extern s32 D_80075568;
extern f32 D_80075584;
extern s32 D_8007BDE8;
extern void *D_8007BDEC;
typedef struct 
{
  f32 x;
  f32 y;
  f32 z;
} F32x3;
void func_802C49AC(void)
{
  s32 *__base_D_80075568;
  f32 sp10[3];
  f32 sp20[3];
  void *sp30;
  void *sp34;
  s32 *var_v0_2;
  f32 temp_f0;
  f32 temp_f12;
  f32 temp_f14;
  f32 temp_f2;
  f32 temp_f4;
  f32 temp_f5;
  f32 temp_f8;
  volatile unsigned long pad;
  f32 temp_f8_2;
  f32 temp_f9;
  f32 var_f0;
  if (!(D_8002D420 & 0x8000))
  {
    if ((*((s32 **) (((char *) (&D_8007BDE8)) + 0))) == NULL)
    {
      sp30 = NULL;
    }
    else
      if ((*((s32 *) (((char *) (*((s32 **) (((char *) (*((s32 **) (((char *) (&D_8007BDE8)) + 0)))) + 0x88)))) + 0x18))) != 1)
    {
      sp30 = NULL;
    }
    else
    {
      sp30 = *((s32 **) (((char *) (&D_8007BDE8)) + 0));
      D_8004EC88 = *((s32 **) (((char *) (&D_8007BDE8)) + 0));
    }
    if (D_8007BDEC == NULL)
    {
      sp34 = NULL;
    }
    else
      if ((*((s32 *) (((char *) (*((s32 **) (((char *) D_8007BDEC) + 0x88)))) + 0x18))) == 1)
    {
      D_8004EC8C = D_8007BDEC;
      sp34 = D_8007BDEC;
    }
    else
    {
      sp34 = NULL;
    }
    if (sp30 == NULL)
    {
      if (sp34 != NULL)
      {
        if (sp34 != NULL)
        {
          void *var_v0;
          var_v0 = D_8007BDEC;
          goto block_24;
        }
        goto block_25;
      }
    }
    else
    {
      if (sp34 != NULL)
      {
        void *var_v0;
        temp_f9 = (*((f32 *) (((char *) (*((s32 **) (((char *) (&D_8007BDE8)) + 0)))) + 0))) - (*((f32 *) (((char *) (__base_D_80075568 = &D_80075568)) + 0x24)));
        temp_f5 = (*((f32 *) (((char *) (*((s32 **) (((char *) (&D_8007BDE8)) + 0)))) + 4))) - (*((f32 *) (((char *) __base_D_80075568) + 0x28)));
        temp_f4 = (*((f32 *) (((char *) (*((s32 **) (((char *) (&D_8007BDE8)) + 0)))) + 8))) - (*((f32 *) (((char *) __base_D_80075568) + 0x2C)));
        var_v0 = *((s32 **) (((char *) (&D_8007BDE8)) + 4));
        temp_f0 = (*((f32 *) (((char *) var_v0) + 0))) - (*((f32 *) (((char *) __base_D_80075568) + 0x24)));
        temp_f2 = (*((f32 *) (((char *) var_v0) + 4))) - (*((f32 *) (((char *) __base_D_80075568) + 0x28)));
        temp_f8 = (*((f32 *) (((char *) var_v0) + 8))) - (*((f32 *) (((char *) __base_D_80075568) + 0x2C)));
        if ((((temp_f9 * temp_f9) + (temp_f5 * temp_f5)) + (temp_f4 * temp_f4)) < (((temp_f0 * temp_f0) + (temp_f2 * temp_f2)) + (temp_f8 * temp_f8)))
        {
          sp10[0] = *((f32 *) (((char *) (*((s32 **) (((char *) (&D_8007BDE8)) + 0)))) + 0));
          sp10[1] = *((f32 *) (((char *) (*((s32 **) (((char *) (&D_8007BDE8)) + 0)))) + 4));
          sp10[2] = *((f32 *) (((char *) (*((s32 **) (((char *) (&D_8007BDE8)) + 0)))) + 8));
          var_v0_2 = (s32 *) 0x80070000;
        }
        else
        {
          goto block_24;
        }
      }
      else
      {
        void *var_v0;
        var_v0 = *((s32 **) (((char *) (&D_8007BDE8)) + 0));
        block_24:
        *((F32x3 *) (&sp10[0])) = *((F32x3 *) (((char *) var_v0) + 0x0));

        block_25:
        var_v0_2 = __base_D_80075568;

      }
      temp_f12 = sp10[0] - (*((f32 *) (((char *) var_v0_2) + 0x24)));
      temp_f14 = sp10[2] - (*((f32 *) (((char *) var_v0_2) + 0x2C)));
      sp20[0] = temp_f12;
      sp20[1] = sp10[1] - (*((f32 *) (((char *) var_v0_2) + 0x28)));
      sp20[2] = temp_f14;
      if (temp_f14 != 0.0f)
      {
        var_f0 = sqrtf(temp_f12) * (*((f32 *) 0x218458));
      }
      else
      {
        var_f0 = (f32) ((((f64) (temp_f12 * (*((f32 *) 0x21845C)))) / fabs((f64) temp_f12)) * (*((f64 *) 0x218460)));
      }
      if (var_f0 < 0.0f)
      {
        do
        {
          var_f0 += *((f32 *) 0x218468);
        }
        while (var_f0 < 0.0f);
      }
      temp_f8_2 = *((f32 *) 0x21846C);
      if (temp_f8_2 < var_f0)
      {
        do
        {
          var_f0 -= temp_f8_2;
        }
        while (temp_f8_2 < var_f0);
      }
      D_80075584 = var_f0;
    }
  }
}

