s32 func_80224240(void *, s32);
s32 func_802383C0(void *);
s32 func_802397D0(void *);
s32 func_8023981C(void *);
s32 func_802398C8(void *, s32, s32 *);
s32 func_8023E4F8(u16, s32 *, u16, s16 *);
s32 func_8023EB4C(void *, void *);
s32 func_802BD278();
extern s32 D_8002C1B0;
extern void *D_8005EA2C;
extern void *D_80061A10;
extern s32 D_80075568;
typedef struct 
{
  char pad0[0x64];
  void *m64;
  char pad68[0x10];
  u16 m78;
  char pad7A[0x6];
  s32 m80;
} Rec_func_8023E2AC_arg0;
typedef struct 
{
  char pad0[0x40];
  s32 m40;
  char pad44[0x4];
  void *m48;
  s32 m4C;
} Rec_func_8023E2AC_arg1;
typedef struct 
{
  char pad0[0x3C];
  f32 m3C;
} Rec_func_8023E2AC_var_v1;
typedef struct 
{
  u16 m0;
  char pad2[0x6];
  s32 m8;
  s32 mC;
} Rec_func_8023E2AC_temp_s7;
typedef struct 
{
  u16 m0;
  u16 m2;
} Rec_func_8023E2AC_var_s0;
typedef struct 
{
  char pad0[0x3C];
  u16 m3C;
} Rec_func_8023E2AC_D_80061A10;
inline static int inline_fn(s8 *arg0)
{
  return (*((u16 *) arg0)) != 0;
}

void func_8023E2AC(void *arg0, void *arg1)
{
  u8 sp10[0x30];
  s16 sp40;
  s32 temp_a1;
  s32 temp_v1;
  s32 var_s1;
  s32 var_s2;
  s32 var_s4;
  s32 var_s5;
  s32 var_s5_2;
  s32 var_s6;
  u16 temp_a0;
  u16 temp_a2;
  u16 var_s4_2;
  void *temp_s7;
  void *var_s0;
  void *var_s3;
  void *var_v1;
  D_80061A10 = ((Rec_func_8023E2AC_arg0 *) arg0)->m64;
  temp_v1 = ((Rec_func_8023E2AC_arg0 *) arg0)->m80;
  temp_s7 = ((Rec_func_8023E2AC_arg1 *) arg1)->m48;
  D_8002C1B0 = temp_v1;
  if (temp_v1 != 0)
  {
    var_s5 = 0;
    func_802397D0(D_8005EA2C + 0x3C);
    var_v1 = D_8005EA2C;
    do
    {
      var_s5 += 1;
      ((Rec_func_8023E2AC_var_v1 *) var_v1)->m3C = (f32) (((Rec_func_8023E2AC_var_v1 *) var_v1)->m3C * (*((f32 *) 0x202628)));
      var_v1 += 4;
    }
    while (var_s5 < 0xC);
    var_s4 = 0xFF;
    var_s6 = ((Rec_func_8023E2AC_arg1 *) arg1)->m40;
    var_s5_2 = 0;
    sp40 = 0;
    if (((Rec_func_8023E2AC_temp_s7 *) temp_s7)->m0 != 0)
    {
      var_s3 = ((Rec_func_8023E2AC_temp_s7 *) temp_s7)->m8 + 6;
      do
      {
        func_802398C8(D_8005EA2C + 0x3C, var_s6, sp10);
        var_s4 &= func_8023E4F8(*((u16 *) (((s8 *) var_s3) + 2)), sp10, *((u16 *) (((s8 *) var_s3) + (-2))), &sp40);
        if ((*((u16 *) (((s8 *) var_s3) + 0))) != 0)
        {
          var_s2 = 0;
          {
            void *__fence_temp_s7;
            do
            {
              __fence_temp_s7 = temp_s7;
            }
            while (0);
            var_s1 = ((*((u16 *) (((s8 *) var_s3) + 4))) * 0x3C) + ((Rec_func_8023E2AC_temp_s7 *) __fence_temp_s7)->mC;
          }
          if (inline_fn(((s8 *) var_s3) + 0))
          {
            var_s0 = var_s1 + 6;
            do
            {
              do
              {
                func_802398C8(D_8005EA2C + 0x3C, var_s1 + 0xC, sp10);
                var_s2 += 1; var_s1 += 0x3C; temp_a0 = ((Rec_func_8023E2AC_var_s0 *) var_s0)->m2; temp_a2 = ((Rec_func_8023E2AC_var_s0 *) var_s0)->m0; var_s0 += 0x3C; var_s4 &= func_8023E4F8(temp_a0, sp10, temp_a2, &sp40);
              }
              while (var_s2 < ((s32) (*((u16 *) (((s8 *) var_s3) + 0)))));
            }
            while (0);
          }
        }
        var_s5_2 += 1;
        var_s3 += 0xC;
        var_s6 += 0x40;
      }
      while (var_s5_2 < ((s32) ((Rec_func_8023E2AC_temp_s7 *) temp_s7)->m0));
    }
    if (arg0 == (&D_80075568))
    {
      func_802BD278();
    }
    func_8023981C(D_8005EA2C + 0x3C);
    if ((var_s4 << 0x10) == 0)
    {
      var_s4_2 = ((Rec_func_8023E2AC_arg0 *) arg0)->m78;
      if ((sp40 == 0) && (var_s4_2 & 2))
      {
        var_s4_2 &= 0xFFFD;
      }
      if (((Rec_func_8023E2AC_arg1 *) arg1)->m4C != 0)
      {
        func_8023EB4C(D_80061A10, arg1);
      }
      if (((Rec_func_8023E2AC_D_80061A10 *) D_80061A10)->m3C & 8)
      {
        func_802383C0(arg0);
      }
      func_80224240(arg0, (var_s4_2 >> 1) & 1);
    }
  }
}

