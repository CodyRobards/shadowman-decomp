s32 func_80109318(s32, void *, s32);
f32 func_801132A0(f32);
s32 func_80113AD0();
f32 func_80113BE0(f32, s32);
s32 func_8026E2F4(s32);
s32 func_802A1140(void *, f32 *, f32, f32, f32, s32, f32, s32, s32, s32, s32);
s32 func_802D2240(f32);
extern s32 D_203964;
extern s32 D_80052770;
typedef struct 
{
  int value;
} __repair_field_0;
typedef struct 
{
  u8 pad_0[0x18];
  f32 f18;
  f32 f1C;
  u8 pad_20[0x8];
  f32 f28;
  u8 pad_2C[0x40];
  void *f6C;
  u8 pad_70[0xA];
  s16 f7A;
} PtrRec_temp_s0;
typedef struct 
{
  s32 m0;
  s32 m4;
  s32 m8;
  s32 mC;
  s32 m10;
  s32 m14;
  s32 m18;
} Rec_func_8025AAE4_D_203964_arg;
typedef struct 
{
  char pad0[0x8];
  void *m8;
} Rec_func_8025AAE4_arg0;
typedef struct 
{
  char pad0[0x4];
  s32 m4;
  char pad8[0x4];
  f32 mC;
} Rec_func_8025AAE4_temp_s2;
void func_8025AAE4(void *arg0)
{
  void *D_203964_arg;
  s32 sp30[9];
  f32 sp50;
  s32 sp54;
  f32 sp58;
  f32 temp_fs0;
  f32 temp_fs0f;
  f32 temp_fs1;
  f32 temp_fv0f;
  f32 temp_fv1;
  s32 temp_ret;
  s32 temp_v1;
  s32 temp_v1_2;
  s32 var_s1;
  s32 var_s3;
  void *temp_s0;
  void *temp_s2;
  f32 temp;
  s32 temp2;
  s32 temp3;
  do
  {
    D_203964_arg = &D_203964;
    sp30[0] = ((Rec_func_8025AAE4_D_203964_arg *) D_203964_arg)->m0;
    sp30[1] = ((Rec_func_8025AAE4_D_203964_arg *) D_203964_arg)->m4;
    do
    {
 do { sp30[2] = ((Rec_func_8025AAE4_D_203964_arg *) D_203964_arg)->m8; } while (0);
      sp30[3] = ((Rec_func_8025AAE4_D_203964_arg *) D_203964_arg)->mC; sp30[4] = ((Rec_func_8025AAE4_D_203964_arg *) D_203964_arg)->m10; sp30[5] = ((Rec_func_8025AAE4_D_203964_arg *) D_203964_arg)->m14;
    }
    while (0);
    sp30[6] = ((Rec_func_8025AAE4_D_203964_arg *) D_203964_arg)->m18;
    temp_s0 = ((Rec_func_8025AAE4_arg0 *) arg0)->m8;
    temp_s2 = ((PtrRec_temp_s0 *) temp_s0)->f6C;
    temp_v1 = ((__repair_field_0 *) temp_s2)->value;
  }
  while (0);
  switch (temp_v1)
  {
    case 0:
      ((PtrRec_temp_s0 *) temp_s0)->f28 = (f32) (((PtrRec_temp_s0 *) temp_s0)->f28 + (*((f32 *) 0x203980)));
      ((__repair_field_0 *) temp_s2)->value = 1;
      return;

    case 1:
      if (func_8026E2F4(0x8D) != 0)
    {
      ((PtrRec_temp_s0 *) temp_s0)->f28 = (f32) (((PtrRec_temp_s0 *) temp_s0)->f28 - (*((f32 *) 0x203984)));
      ((__repair_field_0 *) temp_s2)->value = 2;
      ((Rec_func_8025AAE4_temp_s2 *) temp_s2)->mC = 0.0f;
      ((Rec_func_8025AAE4_temp_s2 *) temp_s2)->m4 = (s32) (&sp30[0])[((PtrRec_temp_s0 *) temp_s0)->f7A];
      return;
    }
      return;

    case 2:
      sp30[6] = ((Rec_func_8025AAE4_temp_s2 *) temp_s2)->m4;
      if (sp30[6] > 0)
    {
      ((Rec_func_8025AAE4_temp_s2 *) temp_s2)->m4 = (s32) (sp30[6] - (*((s32 *) (((char *) (&D_80052770)) + 4))));
      return;
    }
      var_s3 = *((s32 *) (((char *) (&D_80052770)) + 4));
      if (var_s3 != 0)
    {
      temp = *((f32 *) 0x203988);
      temp_fs1 = temp;
      temp_fs0f = *((f32 *) 0x20398C);
      do
      {
        temp_fv0f = ((Rec_func_8025AAE4_temp_s2 *) temp_s2)->mC + (*((f32 *) 0x203990));
        ((Rec_func_8025AAE4_temp_s2 *) temp_s2)->mC = temp_fv0f;
        temp_fv1 = ((PtrRec_temp_s0 *) temp_s0)->f28 - temp_fv0f;
        ((PtrRec_temp_s0 *) temp_s0)->f28 = temp_fv1;
        ((PtrRec_temp_s0 *) temp_s0)->f18 = (f32) (((PtrRec_temp_s0 *) temp_s0)->f18 + (*((f32 *) 0x203994)));
        ((PtrRec_temp_s0 *) temp_s0)->f1C = (f32) (((PtrRec_temp_s0 *) temp_s0)->f1C + (*((f32 *) 0x203998)));
        if (temp_fv1 < temp_fs1)
        {
          var_s1 = 0xA;
          sp54 = 0;
          ((PtrRec_temp_s0 *) temp_s0)->f28 = temp_fs1;
          do
          {
            var_s1 -= 1;
            temp_ret = func_80113AD0();
            temp3 = (temp_ret / 360) * 3;
            temp2 = temp_ret % 360;
            temp_fs0 = ((f32) temp2) * (*((f32 *) 0x20399C));
            do { sp50 = func_80113BE0(temp_fs0, temp3) * temp_fs0f;
            sp58 = func_801132A0(temp_fs0) * temp_fs0f;
            func_802A1140(temp_s0 + 0x24, &sp50, 0.9f, 48.0f, *((f32 *) 0x2039A0), 0x1C, (f32) (func_80113AD0() % 3), 0xC4, 0x9E, 0x80, 0); } while (0);
          }
          while (var_s1 != 0);
          ((__repair_field_0 *) temp_s2)->value = 3;
          func_802D2240(*((f32 *) 0x2039A4));
          func_80109318(0xD4, temp_s0 - (-0x24), 0);
        }
        var_s3 -= 1;
      }
      while (var_s3 != 0);
    }
      break;

  }

}
