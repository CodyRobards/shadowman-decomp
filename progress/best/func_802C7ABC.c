s32 func_80108B30(void);
s32 func_80109DB4(f32, s32);
s32 func_8023DF7C(s32 *, s32 *, s32, s16, s32, s32);
s32 func_802401D0(void *, f32 *, f32);
s32 func_80268E6C(s32, s32);
s32 func_802A1FCC(f32, s32 *, s32, s32);
s32 func_802A52E4(s32, s32);
s32 func_802C77B4();
s32 func_802C7A50();
s32 func_802C7FF4();
f32 func_802C9F60(s32 *);
f32 func_802CA1E4(s32 *);
extern s32 D_8002D420;
extern s32 D_8002DBD0;
extern s32 D_80030E40;
extern s32 D_80044EB0;
extern s32 D_8006A588;
extern s32 D_8006A5B4;
extern s32 D_80075518;
extern s32 D_80075568;
extern s32 D_8007558C;
extern s32 D_80075598;
extern s32 D_800755F8;
unsigned int func_802C7ABC(void)
{
  s32 *__base_D_80044EB0;
  s32 *__base_D_80030E40;
  s32 *__base_D_8002DBD0;
  s32 sp18;
  s32 sp1C;
  f32 sp20;
  f32 sp28[3];
  s32 *temp_a0;
  s32 *temp_s0;
  s32 *var_a0;
  s32 *var_a0_entry;
  s32 var_a2;
  s32 var_a2_2;
  f32 temp_fs0;
  f32 temp_fs0f;
  f32 temp_ft0f;
  f32 temp_ft1;
  f32 temp_fv0f;
  f32 temp_fv0f_2;
  f32 temp_fv1;
  s32 var_s1;
  s32 var_s1_2;
  s32 var_s2;
  s32 var_v0;
  void *temp_v0;
  void *temp_v0_2;
  void *var_s0;
  var_s2 = (s32) func_802C9F60(&D_8007558C);
  var_s1 = (s32) func_802CA1E4(&D_8007558C);
  __base_D_8002DBD0 = &D_8002DBD0;
  if ((*((s32 *) (((char *) __base_D_8002DBD0) + 8))) != 0)
  {
    var_s2 = 0;
  }
  if ((*((s32 *) (((char *) __base_D_8002DBD0) + 0x18))) != 0)
  {
    var_s1 = 0;
  }
  temp_a0 = (&D_8007558C) - 0x24;
  if (((*((f32 *) (((char *) temp_a0) + 0x10))) < 0.0f) && (D_800755F8 != 0))
  {
    func_8023DF7C(temp_a0, &D_80075518, 0x2B, 0xA, 0x32, 2);
  }
  if ((*((s16 *) (((char *) (&D_80075518)) + 0x2E))) >= 0x10)
  {
    volatile unsigned int var_v0_arm;
    if ((var_s2 == 0) && (var_s1 == 0))
    {
      var_a2 = 0x12;
      var_a0_entry = &D_80075568;
      var_v0_arm = 0x28;
      goto block_53;
    }
    if ((*((s16 *) (((char *) (&D_80075518)) + 4))) != 0x17)
    {
      if ((*((s16 *) (((char *) (&D_80075518)) + 4))) == 0x18)
      {
        if (var_s2 == 0)
        {
          var_a2 = 0x12;
          var_a0_entry = &D_80075568;
          var_v0_arm = 0x28;
          goto block_53;
        }
        goto block_25;
      }
      if (((*((s16 *) (((char *) (&D_80075518)) + 4))) == 0x19) && (var_s1 == 0))
      {
        var_a0_entry = &D_80075568;
        var_a2 = 0x12;
        var_v0_arm = 0x28;
        goto block_53;
      }
      goto block_25;
    }
    if (var_s2 == 0)
    {
      var_a2_2 = 0x19;
      goto block_18;
    }
    if (var_s1 == 0)
    {
      var_a2_2 = 0x18;
      block_18:
      func_8023DF7C(&D_80075568, &D_80075518, var_a2_2, *((s16 *) (((char *) (&D_80075518)) + 0x16)), 0x28, 2);

    }
    block_25:
    func_802C77B4();

    __base_D_80044EB0 = &D_80044EB0;
    if ((*((s16 *) (((char *) __base_D_80044EB0) + 0x11E))) != 0)
    {
      var_s1_2 = 0;
      var_s0 = (void *) ((0x108) + (s32) __base_D_80044EB0);
      temp_fs0 = *((f32 *) 0x21855C);
      temp_fs0f = *((f32 *) 0x218560);
      for (;;)
      {
        if ((*((s32 *) (((char *) var_s0) + 0x1C))) != (-1))
        {
          temp_v0 = *((s32 **) (((char *) var_s0) + 0x24));
          if (temp_v0 != NULL)
          {
            if (!((*((u8 *) (((char *) temp_v0) + 1))) & 0x20))
            {
              var_s0 += 0xC;
              goto block_37;
            }
            __base_D_80030E40 = &D_80030E40;
            if ((*((s32 *) (((char *) __base_D_80030E40) + 0x14))) & 1)
            {
              func_802A52E4(1, 9);
              func_802A52E4(1, 0xD);
              func_802A52E4(1, 7);
              func_802A52E4(1, 0xB);
              var_s0 += 0xC;
              block_37:
              var_s1_2 += 1;

              if (var_s1_2 >= 5)
              {
                goto block_38;
              }
              continue;
            }
            if (func_80108B30() == 0)
            {
              func_80109DB4(temp_fs0, 0);
              func_80268E6C(1, -0x3E8);
            }
            func_802A1FCC(temp_fs0, &D_80075518, 9, 0);
            func_802A1FCC(temp_fs0, &D_80075518, 0xD, 0);
            func_802A1FCC(temp_fs0f, &D_80075518, 7, 0);
            func_802A1FCC(temp_fs0f, &D_80075518, 0xB, 0);
            var_a0 = &D_80075568;
            var_a2 = 0x12;
            var_v0_arm = 0x28;
            goto block_53;
          }
          goto block_38;
        }
        break;
      }

      goto block_39;
    }
    goto block_38;
  }
  block_38:
  block_39:
  if ((D_8002D420 & 1) && ((*((s16 *) (((char *) (&D_80075518)) + 0x2E))) >= 2))
  {
    temp_v0_2 = (&D_80075598) + 4;
    sp18 = 0;
    sp1C = 0;
    sp20 = *((f32 *) 0x218564);
    temp_fv0f = *((f32 *) (((char *) (&sp18)) + 4));
    temp_ft0f = *((f32 *) (((char *) (&sp18)) + 8));
    temp_s0 = temp_v0_2 - 0x34;
    temp_fv1 = (temp_fv0f * (*((f32 *) (((char *) temp_v0_2) + 4)))) + (temp_ft0f * (*((f32 *) (((char *) temp_v0_2) + 8))));
    temp_ft1 = (temp_fv0f * (*((f32 *) (((char *) temp_v0_2) + 0x10)))) + (temp_ft0f * (*((f32 *) (((char *) temp_v0_2) + 0x14))));
    temp_fv0f_2 = (temp_fv0f * (*((f32 *) (((char *) temp_v0_2) + 0x1C)))) + (temp_ft0f * (*((f32 *) (((char *) temp_v0_2) + 0x20))));
    D_8006A5B4 = 3;
    sp28[0] = temp_fv1;
    sp28[1] = temp_ft1;
    sp28[2] = temp_fv0f_2;
    sp28[0] = temp_fv1 + (*((f32 *) (((char *) temp_s0) + 0x24)));
    sp28[1] = temp_ft1 + (*((f32 *) (((char *) temp_s0) + 0x28)));
    sp28[2] = temp_fv0f_2 + (*((f32 *) (((char *) temp_s0) + 0x2C)));
    func_802401D0(temp_v0_2 - 0x10, sp28, 1.0f);
    if (D_8006A588 == 0)
    {
      if (func_802C7FF4() != 0)
      {
        var_a0 = temp_s0;
        if (func_802C7A50() != 0)
        {
          var_a2 = 0x21;
          goto block_52;
        }
      }
    }
    else
      if ((func_802C7FF4() != 0) && (func_802C7A50() != 0))
    {
      var_a0 = temp_s0;
      if ((*((s32 *) (((char *) __base_D_8002DBD0) + 8))) != 0)
      {
        var_a2 = 0x4C;
      }
      else
        if ((*((s32 *) (((char *) __base_D_8002DBD0) + 0x18))) != 0)
      {
        var_a2 = 0x4B;
      }
      else
      {
        var_a0 = temp_s0;
        var_a2 = 0x1B;
      }
      block_52:
      var_v0 = 0x1E;

      block_53:
      func_8023DF7C(var_a0, &D_80075518, var_a2, 0xA, var_v0, 2);

    }
  }


}

