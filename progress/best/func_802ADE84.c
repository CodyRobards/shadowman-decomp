f32 func_8022EC3C(f32);
s32 func_8025D960(f32 *);
s32 func_8029B14C(void *, f32 *, f32, f32, s32);
s32 func_8029FB2C(void *, f32, f32, s32, s32, s32);
s32 func_802A6808(void *);
s32 func_802AE7D0(void *);
extern s32 D_8007DB78;
typedef struct 
{
  s32 w[3];
} __repair_words3;
typedef struct 
{
  char pad0[0xC];
  void *mC;
  char pad10[0x1C];
  f32 m2C;
  f32 m30;
  f32 m34;
  char pad38[0x19];
  s8 m51;
  char pad52[0x2];
  f32 m54;
  f32 m58;
  f32 m5C;
  char pad60[0xC];
  f32 m6C;
  f32 m70;
  f32 m74;
} Rec_func_802ADE84_arg0;
typedef struct 
{
  char pad0[0x14];
  f32 m14;
} Rec_func_802ADE84___base_D_8007DB78;
typedef struct 
{
  u32 m0;
  char pad4[0x4];
  f32 m8;
  f32 mC;
  f32 m10;
  char pad14[0x84];
  void *m98;
} Rec_func_802ADE84_temp_s1;
typedef struct 
{
  char pad0[0x8];
  void *m8;
} Rec_func_802ADE84_temp_a0;
typedef struct 
{
  char pad0[0x24];
  f32 m24;
  f32 m28;
  f32 m2C;
} Rec_func_802ADE84_temp_v0;
inline static int inline_fn(u32 arg0, unsigned int arg1)
{
  return arg0 >= arg1;
}

void func_802ADE84(void *arg0)
{
  s32 *__base_D_8007DB78;
  f32 sp18[3];
  f32 sp28[3];
  f32 temp_f0;
  f32 temp_f0_2;
  f32 temp_f0_3;
  f32 temp_f2;
  f32 temp_f5;
  f32 temp_f5_2;
  f32 temp_f5_3;
  f32 var_a2;
  s32 var_a0_2;
  s32 var_a3;
  s32 var_a3_2;
  s32 var_v0;
  s32 var_v1;
  s32 temp_v1;
  u32 temp_v0_3;
  void *temp_a0;
  void *temp_s1;
  void *temp_v0;
  void *temp_v0_2;
  void *temp_v1_2;
  void *var_a0;
  temp_s1 = ((Rec_func_802ADE84_arg0 *) arg0)->mC;
  __base_D_8007DB78 = &D_8007DB78;
  temp_f5 = ((Rec_func_802ADE84_arg0 *) arg0)->m30 - ((Rec_func_802ADE84___base_D_8007DB78 *) __base_D_8007DB78)->m14;
  temp_a0 = ((Rec_func_802ADE84_temp_s1 *) temp_s1)->m98;
  ((Rec_func_802ADE84_arg0 *) arg0)->m30 = temp_f5;
  if (temp_f5 <= 0.0f)
  {
    ((Rec_func_802ADE84_arg0 *) arg0)->m30 = 0.0f;
  }
  temp_v1 = ((Rec_func_802ADE84_arg0 *) arg0)->m51;
  ((Rec_func_802ADE84_arg0 *) arg0)->m34 = (f32) (((Rec_func_802ADE84_arg0 *) arg0)->m34 + (((Rec_func_802ADE84___base_D_8007DB78 *) __base_D_8007DB78)->m14 * (*((f32 *) 0x2166C4))));
  if (temp_v1 == 0)
  {
    func_802A6808(arg0);
    ((Rec_func_802ADE84_arg0 *) arg0)->m70 = (f32) (((Rec_func_802ADE84_arg0 *) arg0)->m70 - (((Rec_func_802ADE84___base_D_8007DB78 *) __base_D_8007DB78)->m14 * (*((f32 *) 0x2166C8))));
    if (((Rec_func_802ADE84_arg0 *) arg0)->m30 <= (*((f32 *) 0x2166CC)))
    {
      temp_f0 = *((f32 *) 0x2166D0);
      ((Rec_func_802ADE84_arg0 *) arg0)->m2C = temp_f0;
      ((Rec_func_802ADE84_arg0 *) arg0)->m30 = temp_f0;
      ((Rec_func_802ADE84_arg0 *) arg0)->m51 = (s8) (((u8) ((Rec_func_802ADE84_arg0 *) arg0)->m51) + 1);
    }
  }
  else
    if (temp_v1 == 1)
  {
    if (temp_s1 != NULL)
    {
      if (temp_a0 != NULL)
      {
        temp_v0 = ((Rec_func_802ADE84_temp_a0 *) temp_a0)->m8;
        if (temp_v0 != NULL)
        {
          sp28[0] = ((Rec_func_802ADE84_temp_v0 *) temp_v0)->m24 - ((Rec_func_802ADE84_arg0 *) arg0)->m54;
          sp28[1] = ((Rec_func_802ADE84_temp_v0 *) temp_v0)->m28 - ((Rec_func_802ADE84_arg0 *) arg0)->m58;
          sp28[2] = ((Rec_func_802ADE84_temp_v0 *) temp_v0)->m2C - ((Rec_func_802ADE84_arg0 *) arg0)->m5C;
          func_8025D960(sp28);
          temp_f2 = *((f32 *) 0x2166D4);
          sp28[0] *= temp_f2 - ((((Rec_func_802ADE84_arg0 *) arg0)->m30 / ((Rec_func_802ADE84_arg0 *) arg0)->m2C) * temp_f2);
          sp28[1] *= temp_f2 - ((((Rec_func_802ADE84_arg0 *) arg0)->m30 / ((Rec_func_802ADE84_arg0 *) arg0)->m2C) * temp_f2);
          sp28[2] *= temp_f2 - ((((Rec_func_802ADE84_arg0 *) arg0)->m30 / ((Rec_func_802ADE84_arg0 *) arg0)->m2C) * temp_f2);
          ((Rec_func_802ADE84_arg0 *) arg0)->m6C = sp28[0];
          ((Rec_func_802ADE84_arg0 *) arg0)->m70 = sp28[1];
          ((Rec_func_802ADE84_arg0 *) arg0)->m74 = sp28[2];
        }
      }
      else
      {
        ((Rec_func_802ADE84_arg0 *) arg0)->m70 = (f32) (((Rec_func_802ADE84_arg0 *) arg0)->m70 - (((Rec_func_802ADE84___base_D_8007DB78 *) __base_D_8007DB78)->m14 * (*((f32 *) 0x2166D8))));
      }
    }
    func_802A6808(arg0);
  }
  if (!(((Rec_func_802ADE84_arg0 *) arg0)->m51 != 2))
  {
    temp_f0_2 = (((Rec_func_802ADE84_arg0 *) arg0)->m30 / ((Rec_func_802ADE84_arg0 *) arg0)->m2C) * (*((f32 *) 0x2166DC));
    temp_f5_2 = *((f32 *) 0x2166E0);
    if (!(temp_f5_2 <= temp_f0_2))
    {
      var_a3_2 = (s32) temp_f0_2;
    }
    else
    {
      var_a3_2 = (s32) (temp_f0_2 - temp_f5_2); var_a3_2 = var_a3_2 | 0x80000000;
    }
    temp_f0_3 = (((Rec_func_802ADE84_arg0 *) arg0)->m30 / ((Rec_func_802ADE84_arg0 *) arg0)->m2C) * (*((f32 *) 0x2166E4));
    temp_f5_3 = *((f32 *) 0x2166E8);
    if (temp_f5_3 > temp_f0_3)
    {
      var_v1 = (s32) temp_f0_3;
    }
    else
    {
      var_v1 = (s32) (temp_f0_3 - temp_f5_3); var_v1 = var_v1 | 0x80000000;
    }
    var_a0 = arg0 + 0x54;
    var_a3 = var_a3_2 & 0xFF;
    var_a2 = (((Rec_func_802ADE84_arg0 *) arg0)->m30 / ((Rec_func_802ADE84_arg0 *) arg0)->m2C) * (*((f32 *) 0x2166EC));
    ;
    func_8029FB2C(var_a0, 2.0f, var_a2, var_a3, var_v1 & 0xFF, 0);
  }
  else
  {
    var_a0 = arg0 + 0x54;
    var_a3 = 0xFF;
    var_a2 = 500.0f;
    var_v0 = 0xF7;
    __repair_rows_: { func_8029FB2C(var_a0, 2.0f, var_a2, var_a3, var_v0, 0); }
if (0) goto __repair_rows_;
  }
  if ((*((f32 *) 0x2166F4)) < func_8022EC3C(*((f32 *) 0x2166F0)))
  {
    sp18[0] = -((Rec_func_802ADE84_arg0 *) arg0)->m6C;
    sp18[1] = -((Rec_func_802ADE84_arg0 *) arg0)->m70;
    sp18[2] = -((Rec_func_802ADE84_arg0 *) arg0)->m74;
    func_8029B14C(arg0 + 0x54, sp18, 0.8f, 30.0f, 2);
  }
  if (temp_s1 != NULL)
  {
    var_a0_2 = 0xB;
    __repair_rows:
    {
      temp_v1_2 = temp_s1 + (var_a0_2 * 0xC);
      var_a0_2 -= 1;
      temp_v0_2 = temp_s1 + (var_a0_2 * 0xC);
      *((__repair_words3 *) (((char *) temp_v1_2) + 0x8)) = *((__repair_words3 *) (((s8 *) temp_v0_2) + 0x8));
    }

    if (var_a0_2 != 0)
    {
      goto __repair_rows;
    }
    ((Rec_func_802ADE84_temp_s1 *) temp_s1)->m8 = (f32) (((Rec_func_802ADE84_arg0 *) arg0)->m54 - ((Rec_func_802ADE84_arg0 *) arg0)->m6C);
    ((Rec_func_802ADE84_temp_s1 *) temp_s1)->mC = (f32) (((Rec_func_802ADE84_arg0 *) arg0)->m58 - ((Rec_func_802ADE84_arg0 *) arg0)->m70);
    temp_v0_3 = ((Rec_func_802ADE84_temp_s1 *) temp_s1)->m0 + 1;
    ((Rec_func_802ADE84_temp_s1 *) temp_s1)->m0 = temp_v0_3;
    ((Rec_func_802ADE84_temp_s1 *) temp_s1)->m10 = (f32) (((Rec_func_802ADE84_arg0 *) arg0)->m5C - ((Rec_func_802ADE84_arg0 *) arg0)->m74);
    if (inline_fn(temp_v0_3, 0xDU))
    {
      ((Rec_func_802ADE84_temp_s1 *) temp_s1)->m0 = 0xCU;
    }
  }
  if (((Rec_func_802ADE84_arg0 *) arg0)->m30 <= 0.0f)
  {
    func_802AE7D0(arg0);
  }
}

