extern float D_8007558C;
extern float D_80075590;
extern int D_80075594;
s32 func_80231D44(f32, f32, s32, void *);
s32 func_802BDF08(f32, f32, s32, s32, f32);
extern void *D_8002E0A4;
extern f32 D_8005E6E8;
extern volatile unsigned int D_8005E9D8;
extern void *D_8005E9F0;
extern s32 D_8005E9F4;
extern char D_80075568[];
void func_802BE0A8(void)
{
    float *__base_D_80075590;
  char *var_s0;
  f32 temp_fs0;
  f32 temp_fs0_2;
  f32 temp_fs0f;
  f32 temp_fv0f;
  f32 temp_fv0f_2;
  char *var_s2;
  s32 temp_s7;
  s16 temp_v1;
  s32 var_s1;
  s32 var_s3;
  void *temp_s0;
  void *var_s1_2;
  D_8005E9F4 = 0;
  D_8005E9D8 = 0;
  temp_s7 = *((s16 *) (((char *) D_8005E9F0) + 0x22));
  var_s2 = *((s16 **) (((char *) D_8005E9F0) + 0xC));
  var_s3 = 0;
  if (temp_s7 > 0)
  {
    var_s0 = var_s2 + 0x10;
    var_s1 = var_s2 + 4;
    temp_fs0f = *((f32 *) 0x218168);
    temp_fs0 = *((f32 *) 0x21816C);
    do
    {
      temp_v1 = *((s16 *) var_s2);
      switch (temp_v1)
      {
      default:
        var_s0 += 0x1C;
      
        break;
      __base_D_80075590 = &D_80075590;
      case 2:
        if (func_802BDF08(D_8007558C, (*__base_D_80075590) - temp_fs0f, D_80075594, var_s1, temp_fs0) != 0)
        {
          if (D_8005E9F4 == 0)
          {
            D_8005E6E8 = *((f32 *) var_s0);
            D_8005E9F4 = 1;
            goto block_18;
          }
          temp_fv0f_2 = *((f32 *) var_s0);
          if (D_8005E6E8 < temp_fv0f_2)
          {
            D_8005E6E8 = temp_fv0f_2;
            goto block_18;
          }
          var_s0 += 0x1C;
        }
        else
        {
            goto block_18;
        }
      
        break;
      case 6:
        if (func_802BDF08(D_8007558C, (*__base_D_80075590) - temp_fs0f, D_80075594, var_s1, temp_fs0) != 0)
        {
          if (D_8005E9F4 == 0)
          {
            D_8005E6E8 = *((f32 *) var_s0);
            D_8005E9F4 = 1;
          }
          else
          {
            temp_fv0f = *((f32 *) var_s0);
            if (D_8005E6E8 < temp_fv0f)
            {
              D_8005E6E8 = temp_fv0f;
            }
          }
          D_8005E9D8 = 1;
        }
        goto block_18;
      
        break;
      block_18:
          var_s0 += 0x1C;
          break;
}
      do
      {
        var_s1 += 0x1C;
      }
      while (0);
      do
      {
        var_s3 += 1;
      }
      while (0);
      do
      {
        var_s2 += 0x1C;
      }
      while (0);
    }
    while (var_s3 < temp_s7);
  }
  var_s1_2 = D_8002E0A4;
  if (var_s1_2 != NULL)
  {
    temp_fs0_2 = *((f32 *) 0x218170);
    do
    {
      temp_s0 = *((void **) (((char *) var_s1_2) + 8));
      do { if ((temp_s0 != NULL) && (func_80231D44(D_8007558C, (*__base_D_80075590) - temp_fs0_2, D_80075594, temp_s0) != 0))
      {
        D_8005E6E8 = *((f32 *) (((char *) temp_s0) + 0xC));
        D_8005E9F4 = 1;
        D_8005E9D8 = 1;
      } } while (0);
      var_s1_2 = *((void **) (((char *) var_s1_2) + 0));
    }
    while (var_s1_2 != NULL);
  }
}

