s32 func_80109318(s32, void *, s32);
s32 func_802A5EC4(f32 *, f32 *, s32 *, s32, s32, s32);
extern s32 D_21788C;
extern s32 D_80052770;
typedef struct 
{
  unsigned char pad[16];
  int value;
} __repair_field_10;
typedef struct 
{
  f32 x;
  f32 y;
  f32 z;
} F32x3;
unsigned char func_8024B914(void *arg0)
{
  int __repair_load_4;
  f32 sp18[3];
  f32 sp28[3];
  s32 sp38[3];
  f32 sp48[3];
  f32 temp_f0;
  f32 temp_f0_2;
  f32 temp_f0_3;
  f32 temp_f0_4;
  f32 temp_f0_5;
  f32 temp_f2;
  f32 temp_f2_2;
  f32 temp_f5;
  f32 temp_f5_2;
  s16 temp_v0;
  s32 temp_a1;
  s32 temp_a2;
  s32 sep_temp_a2;
  void *temp_s4;
  void *temp_s5;
  void *temp_v0_2;
  temp_s5 = *((s32 **) (((char *) arg0) + 8));
  temp_s4 = *((s32 **) (((char *) temp_s5) + 0x6C));
  temp_a1 = ((__repair_field_10 *) temp_s4)->value;
  if (temp_a1 != 1)
  {
    if (temp_a1 < 2)
    {
      if (temp_a1 != 0)
      {
        return;
      }
      temp_f0 = *((f32 *) (((char *) temp_s5) + 0x1C));
      *((s32 *) (((char *) temp_s4) + 4)) = 0;
      ((__repair_field_10 *) temp_s4)->value = 2;
      *((f32 *) (((char *) temp_s4) + 8)) = temp_f0;
      *((f32 *) (((char *) temp_s4) + 0xC)) = temp_f0;
      temp_v0 = *((s16 *) (((char *) temp_s5) + 0x7A));
      *((s32 *) (((char *) temp_s4) + 0x14)) = (s32) temp_v0;
      if (temp_v0 == 0)
      {
        *((s32 *) (((char *) temp_s4) + 0x14)) = 0x32;
      }
    }
    else
    {
      if (temp_a1 != 2)
      {
        return;
      }
      temp_f5 = (*((f32 *) (((char *) temp_s5) + 0x1C))) + D_80074BC0;
      temp_f2 = *((f32 *) 0x202E78);
      *((f32 *) (((char *) temp_s5) + 0x1C)) = temp_f5;
      if (((*((f32 *) (((char *) temp_s4) + 0xC))) + temp_f2) <= temp_f5)
      {
        temp_f0_2 = (*((f32 *) (((char *) temp_s4) + 0xC))) + temp_f2;
        ((__repair_field_10 *) temp_s4)->value = 1;
        *((f32 *) (((char *) temp_s5) + 0x1C)) = temp_f0_2;
        *((f32 *) (((char *) temp_s4) + 0xC)) = temp_f0_2;
      }
    }
  }
  else
  {
    temp_a2 = (*((s32 *) (((char *) temp_s4) + 4))); sep_temp_a2 = ((*((s32 *) (((char *) (&D_80052770)) + 4)))) + temp_a2; temp_a2 = sep_temp_a2;
    *((s32 *) (((char *) temp_s4) + 4)) = temp_a2;
    if ((*((s32 *) (((char *) temp_s4) + 0x18))) == 0)
    {
      if ((((s32) (*((s32 *) (((char *) temp_s4) + 0x14)))) / 2) < temp_a2)
      {
        temp_v0_2 = temp_s5 + 0x34;
        *((s32 *) (((char *) temp_s4) + 0x18)) = temp_a1;
        sp18[0] = *((f32 *) (((char *) temp_s5) + 0x24));
        temp_f5_2 = *((f32 *) 0x202E80);
        sp18[1] = (*((f32 *) (((char *) temp_s5) + 0x28))) + (*((f32 *) 0x202E7C));
        temp_f0_3 = *((f32 *) (((char *) temp_s5) + 0x2C));
        do
        {
          sp38[0] = 0; sp38[1] = 0;
        }
        while (0);
        sp38[2] = temp_f5_2;
        sp18[2] = temp_f0_3;
        temp_f0_4 = (*((f32 *) (((char *) temp_v0_2) + 8))) * temp_f5_2;
        sp28[0] = temp_f0_4;
        temp_f0_5 = (*((f32 *) (((char *) temp_v0_2) + 0x14))) * temp_f5_2;
        sp28[1] = temp_f0_5;
        sp28[2] = (*((f32 *) (((char *) temp_v0_2) + 0x20))) * temp_f5_2;
        *((F32x3 *) (&sp48[0])) = *((F32x3 *) (&sp18[0]));
        sp18[0] += temp_f0_4;
        sp18[1] += temp_f0_5;
        sp18[2] = temp_f0_3 + sp28[2];
        func_802A5EC4(sp18, sp28, &D_21788C, 0, 2, 0);
        temp_f0_5 = -sp28[0];
        temp_f0_4 = -sp28[2];
        sp28[0] = temp_f0_5;
        do
        {
          sp28[2] = temp_f0_4; sp18[1] = sp48[1]; sp18[2] = sp48[2]; sp18[0] = sp48[0]; sp18[0] += temp_f0_5; sp18[1] += sp28[1]; sp18[2] += temp_f0_4;
          func_802A5EC4(sp18, sp28, &D_21788C, 0, 2, 0);
        }
        while (0);
      }
    }
    __repair_load_4 = *((s32 *) (((char *) temp_s4) + 4));
    if ((*((s32 *) (((char *) temp_s4) + 0x14))) < __repair_load_4)
    {
      *((s32 *) (((char *) temp_s4) + 0x18)) = 0;
      ((__repair_field_10 *) temp_s4)->value = 2;
      *((s32 *) (((char *) temp_s4) + 4)) = 0;
      func_80109318(0x1B2, temp_s5 + 0x24, 0);
      temp_f5_2 = *((f32 *) (((char *) temp_s4) + 8));
      temp_f2_2 = *((f32 *) 0x202E84);
      if (temp_f2_2 < temp_f5_2)
      {
        temp_f0_5 = *((f32 *) (((char *) temp_s4) + 0xC));
        if (temp_f2_2 < temp_f0_5)
        {
          *((f32 *) (((char *) temp_s4) + 8)) = (f32) (temp_f5_2 - temp_f2_2);
          *((f32 *) (((char *) temp_s4) + 0xC)) = (f32) (temp_f0_5 - temp_f2_2);
          *((f32 *) (((char *) temp_s5) + 0x1C)) = (f32) ((*((f32 *) (((char *) temp_s5) + 0x1C))) - temp_f2_2);
        }
      }
    }
  }
}

