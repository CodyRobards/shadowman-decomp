s32 func_80109318(s32, void *, s32);
s32 func_80109A1C(s32);
s32 func_8023B094(void *);
s32 func_80270090(s32);
s32 func_80270E5C(void *);
f32 func_80273A60(s32, f32, s32);
s32 func_80274468();
s32 func_802744E8(void);
extern s32 D_209890;
extern s32 D_80052770;
extern void *D_8006A4FC;
extern s32 D_80074BB0;
extern void *D_8007AFF8;
extern u8 D_8007BDF8;
typedef struct 
{
  char pad0[0x38];
  u8 m38;
  char pad39[0x2];
  u8 m3B;
  char pad3C[0x8];
  s32 m44;
  char pad48[0x12];
  s16 m5A;
  char pad5C[0x40];
  s16 m9C;
  char pad9E[0x2];
  s16 mA0;
  char padA2[0x66];
  s32 m108;
} Rec_func_80281380_D_8007AFF8;
typedef struct 
{
  f32 m0;
  f32 m4;
  f32 m8;
  char padC[0x18];
  s32 m24;
  f32 m28;
  s32 m2C;
  char pad30[0x4];
  f32 m34;
  char pad38[0x2C];
  void *m64;
  void *m68;
} Rec_func_80281380_D_8006A4FC;
typedef struct 
{
  char pad0[0xC];
  s16 mC;
} Rec_func_80281380_temp_v0;
typedef struct 
{
  char pad0[0x2];
  s16 m2;
  s16 m4;
} Rec_func_80281380_var_a1;
typedef struct 
{
  char pad0[0x4];
  f32 m4;
  f32 m8;
  f32 mC;
  f32 m10;
  f32 m14;
  f32 m18;
  f32 m1C;
  f32 m20;
  f32 m24;
  f32 m28;
  f32 m2C;
} Rec_func_80281380_temp_v0_2;
typedef struct 
{
  char pad0[0xC];
  s32 mC;
} Rec_func_80281380_temp_a0;
struct __rows___base_D_209890_34
{
  struct 
  {
    char p0[0x8];
    s16 m8;
    char pa[0x2a];
  } e[1];
};
void func_80281380(void *arg1)
{
  s32 *__base_D_209890;
  f32 temp_ft0;
  f32 temp_ft0f;
  f32 temp_fv1f;
  s16 temp_a1;
  s32 *temp_a0_2;
  u16 temp_a2;
  u8 temp_v1;
  void **var_v0;
  void *temp_a0;
  void *temp_v0;
  void *temp_v0_2;
  void *var_a1;
  s32 temp;
  var_a1 = arg1;
  if (((Rec_func_80281380_D_8007AFF8 *) D_8007AFF8)->m38 == 0x62)
  {
    ((Rec_func_80281380_D_8006A4FC *) D_8006A4FC)->m28 = (f32) (func_80273A60(((Rec_func_80281380_D_8006A4FC *) D_8006A4FC)->m24, ((Rec_func_80281380_D_8006A4FC *) D_8006A4FC)->m28, ((Rec_func_80281380_D_8006A4FC *) D_8006A4FC)->m2C) + (*((f32 *) 0x214B00)));
    func_8023B094(D_8006A4FC);
    temp_v0 = ((Rec_func_80281380_D_8006A4FC *) D_8006A4FC)->m64;
    var_a1 = temp_v0 + 0xC;
    temp_fv1f = (f32) ((Rec_func_80281380_temp_v0 *) temp_v0)->mC;
    temp_v0_2 = D_8006A4FC + 0x34;
    temp_ft0f = (f32) ((Rec_func_80281380_var_a1 *) var_a1)->m2;
    temp_ft0 = (f32) ((Rec_func_80281380_var_a1 *) var_a1)->m4;
    ((Rec_func_80281380_D_8006A4FC *) D_8006A4FC)->m0 = (f32) ((((temp_fv1f * ((Rec_func_80281380_D_8006A4FC *) D_8006A4FC)->m34) + (temp_ft0f * ((Rec_func_80281380_temp_v0_2 *) temp_v0_2)->m4)) + (temp_ft0 * ((Rec_func_80281380_temp_v0_2 *) temp_v0_2)->m8)) + ((Rec_func_80281380_temp_v0_2 *) temp_v0_2)->m24);
    ((Rec_func_80281380_D_8006A4FC *) D_8006A4FC)->m4 = (f32) ((((temp_fv1f * ((Rec_func_80281380_temp_v0_2 *) temp_v0_2)->mC) + (temp_ft0f * ((Rec_func_80281380_temp_v0_2 *) temp_v0_2)->m10)) + (temp_ft0 * ((Rec_func_80281380_temp_v0_2 *) temp_v0_2)->m14)) + ((Rec_func_80281380_temp_v0_2 *) temp_v0_2)->m28);
    ((Rec_func_80281380_D_8006A4FC *) D_8006A4FC)->m8 = (f32) ((((temp_fv1f * ((Rec_func_80281380_temp_v0_2 *) temp_v0_2)->m18) + (temp_ft0f * ((Rec_func_80281380_temp_v0_2 *) temp_v0_2)->m1C)) + (temp_ft0 * ((Rec_func_80281380_temp_v0_2 *) temp_v0_2)->m20)) + ((Rec_func_80281380_temp_v0_2 *) temp_v0_2)->m2C);
  }
  temp_a0 = ((Rec_func_80281380_D_8006A4FC *) D_8006A4FC)->m68;
  __base_D_209890 = &D_209890;
  if ((((struct __rows___base_D_209890_34 *) __base_D_209890)->e[D_80074BB0].m8 == 0) || (D_8007BDF8 == 0))
  {
    ((Rec_func_80281380_temp_a0 *) temp_a0)->mC = 0;
    return;
  }
  ((Rec_func_80281380_temp_a0 *) temp_a0)->mC = 1;
  func_80270E5C(temp_a0);
  temp_v1 = ((Rec_func_80281380_D_8007AFF8 *) D_8007AFF8)->m3B;
  if (temp_v1 != 2)
  {
    temp = (s32) temp_v1;
    if (temp < 3)
    {
      var_v0 = (void **) 0x80070000;
      if (temp_v1 != 0)
      {
      }
      else
      {
        if (((Rec_func_80281380_D_8007AFF8 *) D_8007AFF8)->m9C == 0)
        {
          do
          {
            ((Rec_func_80281380_D_8007AFF8 *) D_8007AFF8)->m9C = 1;
            ((Rec_func_80281380_D_8007AFF8 *) D_8007AFF8)->m44 = (s32) (((Rec_func_80281380_D_8007AFF8 *) D_8007AFF8)->m44 | 0x10000);
            func_80274468();
          }
          while (0);
          func_80109A1C(((Rec_func_80281380_D_8007AFF8 *) D_8007AFF8)->m108);
          ((Rec_func_80281380_D_8007AFF8 *) D_8007AFF8)->m108 = 0;
          func_80109318(0xEE, D_8006A4FC + 0x24, 0);
        }
        temp_a1 = ((Rec_func_80281380_D_8007AFF8 *) D_8007AFF8)->mA0;
        temp_a2 = (u16) ((Rec_func_80281380_D_8007AFF8 *) D_8007AFF8)->mA0;
        if (temp_a1 != 0)
        {
          if ((*((s32 *) (((char *) (&D_80052770)) + 4))) >= temp_a1)
          {
            ((Rec_func_80281380_D_8007AFF8 *) D_8007AFF8)->mA0 = 0;
            func_802744E8();
            var_v0 = (void **) (0x80070000 & 0xFFFFu);
          }
          else
          {
            ((Rec_func_80281380_D_8007AFF8 *) D_8007AFF8)->mA0 = (s16) (temp_a2 - (*((u16 *) (((char *) ((&D_80052770) + 1)) + 2))));
            goto block_18;
          }
        }
        else
        {
          goto block_18;
        }
      }
    }
    else
    {
      var_v0 = (void **) 0x80070000;
      if (temp_v1 != 0xE)
      {
      }
      else
      {
        ((Rec_func_80281380_D_8007AFF8 *) D_8007AFF8)->m5A = 1;
        ((Rec_func_80281380_D_8007AFF8 *) D_8007AFF8)->m44 = (s32) (((Rec_func_80281380_D_8007AFF8 *) D_8007AFF8)->m44 & (~0x2000));
        func_80270090(2);
        goto block_18;
      }
    }
  }
  else
  {
    block_18:
    var_v0 = &D_8006A4FC;

  }
  temp_a0_2 = *((s32 **) (((char *) (*var_v0)) + 0x68));
  if ((*temp_a0_2) == 8)
  {
    *temp_a0_2 = 0;
  }
}

