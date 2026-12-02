s32 func_80234B70(f32,  f32 *,  s32 *);
f32 func_802BAAF8(f32 *, f32 *, f32);
s32 func_802BAC20(f32, f32);
extern s32 D_8002D420;
extern s32 D_80044EB0;
extern s32 D_80045068;
extern void *D_80045404;
extern s32 D_8005EA30;
extern void *D_80061A10;
extern s32 D_80075518;
extern s16 D_80075546;
extern s32 D_80075568;
extern s32 D_8007BDA8;
extern s32 D_8007BE08;
typedef struct 
{
  f32 x;
  f32 y;
  f32 z;
} F32x3;
inline static int inline_fn(s32 arg0)
{
  return arg0 > 1;
}

void func_802BAF28(f32 arg0, s32 arg1, u16 *arg2, void *arg3)
{
  f32 sp10[3];
  f32 sp20[3];
  f32 sp30[3];
  f32 sp40[3];
  char *var_t1;
  s32 *var_t2;
  f32 temp_f0;
  f32 temp_f0_2;
  f32 temp_f20;
  f32 temp_f2;
  f32 temp_f2_3;
  f32 temp_f4;
  f32 temp_f4_2;
  f32 temp_f5;
  f32 temp_f8;
  f32 temp_f8_2;
  f32 temp_f9;
  f32 temp_f9_2;
  f32 temp_f9_3;
  f32 var_f12;
  f32 var_f12_entry;
  f32 var_f12_2;
  f32 var_f12_2_1;
  f32 var_f14;
  f32 var_f8;
  f64 var_f0;
  s32 var_a1;
  s32 var_t3;
  s32 var_t4;
  char *var_a0;
  u16 *var_a2;
  u16 *var_a2_entry;
  u8 temp_v1_2;
  void *temp_a0;
  void *temp_v0;
  void *temp_v0_2;
  void *temp_v0_3;
  void *temp_v0_4;
  void *temp_v1;
  void *temp_v1_3;
  void *var_a3;
  var_a2_entry = arg2;
  var_f12_entry = arg0;
  var_a3 = arg3;
  if (((((*((s16 *) (((s8 *) D_80045404) + 0x16))) != 0) && ((*((s32 *) (((s8 *) D_80045404) + 0))) != 0)) && ((*((u16 *) (((s8 *) (((*((s16 *) (((s8 *) D_80075518) + 4))) * 0x38) + (*((s32 *) (((s8 *) D_80075518) + 0x30))))) + 4))) & 1)) && (((var_t4 = 0, (*((s16 *) (((s8 *) D_80045404) + 0x176))) == 0)) || ((*((s32 *) (((s8 *) D_80045404) + 0x160))) == 0)))
  {
    for (;;)
    {
      if (var_t4 != 0)
      {
        var_t2 = &D_80044EB0;
      }
      else
      {
        var_t2 = &D_80045068;
      }
      var_t3 = 0;
      var_t1 = var_t2;
      loop_10:
      if (((*((s16 *) (((s8 *) var_t2) + 0x16))) != 0) && ((*((s32 *) (((s8 *) var_t2) + 0))) != 0))
      {
        temp_v1 = *((s32 **) (((s8 *) var_t1) + 0x1C));
        if (temp_v1 != ((void *) (-1)))
        {
          var_a3 = *((s32 **) (((s8 *) var_t1) + 0x24));
          if (var_a3 != NULL)
          {
            D_80061A10 = temp_v1;
            temp_a0 = (*((s32 *) (((s8 *) temp_v1) + 0x1C))) + ((*((u16 *) (((s8 *) var_a3) + 8))) * 0x10);
            if (temp_a0 != NULL)
            {
              temp_v0 = *((s32 **) (((s8 *) var_t1) + 0x20));
              if (temp_v0 != NULL)
              {
                temp_v0_2 = *((s32 **) (((s8 *) temp_v0) + 0x88));
                if (temp_v0_2 == NULL)
                {
                  var_f0 = (f64) (*((f32 *) (((s8 *) temp_a0) + 4)));
                  goto block_20;
                }
                if ((*((s16 *) (((s8 *) temp_v0_2) + 0x14))) != 5)
                {
                  temp_f9 = *((f32 *) (((s8 *) temp_a0) + 0));
                  sp30[0] = temp_f9;
                  temp_f5 = *((f32 *) (((s8 *) temp_a0) + 4));
                  sp30[1] = temp_f5;
                  temp_f4 = *((f32 *) (((s8 *) temp_a0) + 8));
                  sp30[2] = temp_f4;
                  temp_v0_3 = *((s32 **) (((s8 *) var_t1) + 0x20));
                  temp_v0_4 = temp_v0_3 + 0x34;
                  sp40[0] = ((temp_f9 * (*((f32 *) (((s8 *) temp_v0_3) + 0x34)))) + (temp_f5 * (*((f32 *) (((s8 *) temp_v0_4) + 4))))) + (temp_f4 * (*((f32 *) (((s8 *) temp_v0_4) + 8))));
                  temp_f2 = ((temp_f9 * (*((f32 *) (((s8 *) temp_v0_4) + 0xC)))) + (temp_f5 * (*((f32 *) (((s8 *) temp_v0_4) + 0x10))))) + (temp_f4 * (*((f32 *) (((s8 *) temp_v0_4) + 0x14))));
                  sp40[1] = temp_f2;
                  sp40[2] = ((temp_f9 * (*((f32 *) (((s8 *) temp_v0_4) + 0x18)))) + (temp_f5 * (*((f32 *) (((s8 *) temp_v0_4) + 0x1C))))) + (temp_f4 * (*((f32 *) (((s8 *) temp_v0_4) + 0x20))));
                  do
                  {
                    var_f0 = (f64) temp_f2;
                  }
                  while (0);
                  block_20:
                  if (fabs(var_f0) < (*((f64 *) 0x217F68)))
                  {
                    var_a1 = 1;
                    var_a2 = (*((s32 *) (((s8 *) D_80061A10) + 0x20))) + ((*((u16 *) (((s8 *) var_a3) + 6))) * 6);
                    temp_v1_2 = *((u8 *) (((s8 *) var_a3) + 0));
                    var_f12 = (f32) (*((s16 *) (((s8 *) (((*var_a2) * 6) + (*((s32 *) (((s8 *) D_80061A10) + 0x18))))) + 2)));
                    if (inline_fn((s32) temp_v1_2))
                    {
                      var_a3 = (void *) temp_v1_2;
                      do
                      {
                        temp_f0 = (f32) (*((s16 *) (((s8 *) (((*((u16 *) ((char *) (var_a2 + 6) + (var_a1 - 1) * 6))) * 6) + (*((s32 *) (((s8 *) D_80061A10) + 0x18))))) + 2)));
                        if (var_f12 < temp_f0)
                        {
                          var_f12 = temp_f0;
                        }
                        var_a1 += 1;
                      }
                      while (var_a1 < ((s32) var_a3));
                    }
                    temp_v1_3 = *((s32 **) (((s8 *) var_t1) + 0x20));
                    temp_f8 = var_f12 - ((*((f32 *) (((s8 *) D_80075568) + 0x28))) - (*((f32 *) 0x217F70)));
                    if ((*((s32 **) (((s8 *) temp_v1_3) + 0x88))) != NULL)
                    {
                      var_f8 = temp_f8 + (*((f32 *) (((s8 *) temp_v1_3) + 0x28)));
                    }
                    else
                    {
                      var_f8 = temp_f8 + (*((f32 *) (((s8 *) D_8005EA30) + 4)));
                    }
                    var_t3 += 1;
                    if (var_f8 < (*((f32 *) 0x217F74)))
                    {
                      var_f14 = (*((f32 *) 0x217F60)) * (*((f32 *) 0x217F78));
                      var_f12_2_1 = var_f8 + (*((f32 *) 0x217F7C));
                      {
                        func_802BAC20(var_f12_2_1, var_f14);
                        break;
                      }
                    }
                    goto block_32;
                  }

                  goto block_31;
                }
                goto block_31;
              }
            }
            goto block_31;
          }
        }
        goto block_33;
      }

      block_31:
      var_t3 += 1;

      block_32:
      var_t1 += 0xC;

      if (var_t3 >= 5)
      {
        block_33:
        var_t4 += 1;

        if (var_t4 >= 2)
        {
          if (((((!(D_8002D420 & 2)) && (((temp_f9_2 = ((*((f32 *) (((s8 *) D_8007BDA8) + 0))) * (*((f32 *) (((s8 *) D_8007BDA8) + 0)))) + ((*((f32 *) (((s8 *) D_8007BDA8) + 8))) * (*((f32 *) (((s8 *) D_8007BDA8) + 8)))), ((((*((f32 *) (((s8 *) D_80075568) + 0xC))) * (*((f32 *) (((s8 *) D_80075568) + 0xC)))) + ((*((f32 *) (((s8 *) D_80075568) + 0x14))) * (*((f32 *) (((s8 *) D_80075568) + 0x14))))) * (*((f32 *) 0x217F80))) < temp_f9_2)) || (temp_f9_2 < (*((f32 *) 0x217F84))))) && (((temp_f4_2 = *((f32 *) 0x217F88), !(temp_f9_2 < temp_f4_2))) || (D_80075546 >= 5))) && (!((*((f32 *) 0x217F8C)) < (((*((f32 *) (((s8 *) D_80075568) + 0xC))) * (*((f32 *) (((s8 *) D_80075568) + 0xC)))) + ((*((f32 *) (((s8 *) D_80075568) + 0x14))) * (*((f32 *) (((s8 *) D_80075568) + 0x14)))))))) && (!(temp_f4_2 < ((((*((f32 *) (((s8 *) D_8007BE08) + 0))) * (*((f32 *) (((s8 *) D_8007BE08) + 0)))) + ((*((f32 *) (((s8 *) D_8007BE08) + 4))) * (*((f32 *) (((s8 *) D_8007BE08) + 4))))) + ((*((f32 *) (((s8 *) D_8007BE08) + 8))) * (*((f32 *) (((s8 *) D_8007BE08) + 8))))))))
          {
            sp10[0] = *((f32 *) (((s8 *) D_80075568) + 0x24));
            sp10[1] = (*((f32 *) (((s8 *) D_80075568) + 0x28))) - (*((f32 *) 0x217F90));
            sp10[2] = *((f32 *) (((s8 *) D_80075568) + 0x2C));
            *((F32x3 *) (&sp20[0])) = *((F32x3 *) (((char *) D_80075568) + 0xC));
            func_80234B70(var_f12,  sp20,  &D_80075568);
            temp_f0_2 = *((f32 *) 0x217F94);
            temp_f2_3 = sp20[1] * temp_f0_2;
            temp_f9_3 = sp20[0] * temp_f0_2;
            temp_f20 = *((f32 *) 0x217F98);
            temp_f8_2 = sp20[2] * temp_f0_2;
            sp20[0] = temp_f9_3;
            sp20[1] = temp_f2_3;
            sp20[2] = temp_f8_2;
            sp20[0] = temp_f9_3 + sp10[0];
            sp20[1] = temp_f2_3 + sp10[1];
            sp20[2] = temp_f8_2 + sp10[2];
            var_f12_2 = temp_f20;
            if (func_802BAAF8(sp10, sp20, temp_f20) == 0.0f)
            {
              var_f14 = *((f32 *) 0x217F9C);
              block_43:
              func_802BAC20(var_f12_2, var_f14);

            }
          }
        }
        else
        {
          continue;
        }
      }
      else
      {
        goto loop_10;
      }
      break;
    }

  }
}

