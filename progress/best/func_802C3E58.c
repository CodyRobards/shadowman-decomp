s32 func_8023DF7C(void *, s32 *, s32, s32, s32, s32);
s32 func_802A52E4(s32, s32);
f32 func_802BAAF8(void *, f32 *, s32);
s32 func_802C0C1C(s32);
s32 func_802C3E08();
f32 func_802C880C(void *);
extern s32 D_218414;
extern s32 D_8002D420;
extern s32 D_80030E54;
extern void *D_80045404;
extern s32 D_8006A510;
extern s32 D_80075518;
extern s32 D_80075598;
extern s32 D_8007559C;
extern s32 D_8007BE68;
void func_802C3E58(void)
{
  s32 *__base_D_8006A510;
  f32 sp18[3];
  f32 sp28[3];
  f32 sp38[3];
  f32 temp_ft0f;
  f32 temp_ft1;
  f32 temp_fv0;
  f32 temp_fv0_2;
  f32 temp_fv0f;
  f32 temp_fv0f_2;
  f32 temp_fv1f;
  f32 var_fv0f;
  void *temp_s1;
  void *temp_s3;
  void *temp;
  if (((D_80030E54 & 8) && (D_8002D420 & 1)) && ((((*((s16 *) (((char *) D_80045404) + 0x176))) != 0) && ((*((s32 *) (((char *) D_80045404) + 0x160))) != 0)) || (((*((s16 *) (((char *) D_80045404) + 0x1CE))) != 0) && ((*((s32 *) (((char *) D_80045404) + 0x1B8))) != 0))))
  {
    temp_s3 = &D_8007559C;
    sp18[0] = 0.0f;
    sp18[1] = 0;
    sp18[2] = *((f32 *) 0x218420);
    do
    {
      temp_fv0f = *((f32 *) (((char *) sp18) + 4));
    }
    while (0);
    temp_ft0f = *((f32 *) (((char *) sp18) + 8));
    temp_fv1f = (temp_fv0f * (*((f32 *) (((char *) temp_s3) + 4)))) + (temp_ft0f * (*((f32 *) (((char *) temp_s3) + 8))));
    temp = temp_s3 - 0x34;
    temp_s1 = temp;
    temp_ft1 = (temp_fv0f * (*((f32 *) (((char *) temp_s3) + 0x10)))) + (temp_ft0f * (*((f32 *) (((char *) temp_s3) + 0x14))));
    temp_fv0f_2 = (temp_fv0f * (*((f32 *) (((char *) temp_s3) + 0x1C)))) + (temp_ft0f * (*((f32 *) (((char *) temp_s3) + 0x20))));
    sp28[1] = temp_ft1;
    sp28[2] = temp_fv0f_2;
    sp28[0] = temp_fv1f;
    sp28[0] = temp_fv1f + (*((f32 *) (((char *) temp_s1) + 0x24)));
    sp28[1] = (*((f32 *) (((char *) temp_s1) + 0x28))) + temp_ft1;
    sp28[2] = (*((f32 *) (((char *) temp_s1) + 0x2C))) + temp_fv0f_2;
    temp_fv0 = func_802BAAF8(temp_s3 - 0x10, sp28, 0x3F800000);
    __base_D_8006A510 = &D_8006A510;
    if (((((*((void **) (((char *) __base_D_8006A510) + 0x90))) != NULL) && (temp_fv0 != sp18[0])) && ((*((u8 *) (((char *) (*((void **) (((char *) __base_D_8006A510) + 0x90)))) + 1))) & 8)) && (func_802C3E08() != 0))
    {
      temp_fv0_2 = func_802C880C(*((void **) (((char *) __base_D_8006A510) + 0x90)));
      var_fv0f = fabsf((*((f32 *) (((char *) temp_s1) + 0x1C))) - temp_fv0_2);
      if ((*((f32 *) 0x218424)) < var_fv0f)
      {
        var_fv0f = (*((f32 *) 0x218428)) - var_fv0f;
      }
      if (var_fv0f < (*((f32 *) 0x21842C)))
      {
        sp38[0] = *((f32 *) (((char *) (&D_218414)) + 0));
        sp38[1] = *((f32 *) (((char *) (&D_218414)) + 4));
        sp38[2] = *((f32 *) (((char *) (&D_218414)) + 8));
        func_802C0C1C(1);
        *((f32 *) (((char *) temp_s1) + 0x1C)) = temp_fv0_2;
        func_8023DF7C(temp_s1, &D_80075518, 0x8E, 0xA, 0x1E, 2);
        *((f32 *) (((char *) temp_s1) + 0x10)) = sp18[0];
        *((f32 *) (((char *) (&D_8007BE68)) + 0)) = (f32) (((sp38[0] * (*((f32 *) (((char *) (&D_80075598)) + 4)))) + (sp38[1] * (*((f32 *) (((char *) temp_s3) + 4))))) + (sp38[2] * (*((f32 *) (((char *) temp_s3) + 8)))));
        *((f32 *) (((char *) (&D_8007BE68)) + 4)) = (f32) (((sp38[0] * (*((f32 *) (((char *) temp_s3) + 0xC)))) + (sp38[1] * (*((f32 *) (((char *) temp_s3) + 0x10))))) + (sp38[2] * (*((f32 *) (((char *) temp_s3) + 0x14)))));
        *((f32 *) (((char *) (&D_8007BE68)) + 8)) = (f32) (((sp38[0] * (*((f32 *) (((char *) temp_s3) + 0x18)))) + (sp38[1] * (*((f32 *) (((char *) temp_s3) + 0x1C))))) + (sp38[2] * (*((f32 *) (((char *) temp_s3) + 0x20)))));
        do
        {
          func_802A52E4(8, 9);
        }
        while (0);
        func_802A52E4(8, 0xD);
        func_802A52E4(8, 0x10);
        func_802A52E4(8, 0x14);
      }
    }
  }
}

