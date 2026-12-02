void *func_8021E37C(s32);
s32 func_80222D10(void *, s32, s32, s32 *, void *);
s32 func_80239A94(f32);
s32 func_8025DD7C(s32 *, s32, s32, s32);
s32 func_80296738(s32);
s32 func_802968C0(s32, s32);
s32 func_802A5D00(void *, f32 *);
f32 func_802A65D0(void *, f32, s32);
extern s32 D_2169F0;
extern s32 *D_8002C1B0;
extern s32 D_8002C844;
extern s32 D_8002D3C0;
extern s32 D_80036B9C;
typedef struct 
{
  char pad0[0xC];
  void *mC;
  char pad10[0x1C];
  f32 m2C;
  f32 m30;
  char pad34[0x20];
  f32 m54;
  f32 m58;
  f32 m5C;
  char pad60[0x2C];
  f32 m8C;
} Rec_func_802B50D0_arg0;
typedef struct 
{
  s32 m0;
  char pad4[0x1C];
  void *m20;
} Rec_func_802B50D0_temp_s6;
typedef struct 
{
  s16 m0;
  s16 m2;
  s16 m4;
  char pad6[0xA];
  s16 m10;
  char pad12[0xE];
  s16 m20;
  char pad22[0xE];
  s16 m30;
} Rec_func_802B50D0_var_s0;
typedef struct 
{
  char pad0[0x2];
  s16 m2;
  s16 m4;
} Rec_func_802B50D0_temp_v1;
typedef struct 
{
  char pad0[0x2];
  s16 m2;
  s16 m4;
} Rec_func_802B50D0_temp_v1_2;
typedef struct 
{
  char pad0[0x2];
  s16 m2;
  s16 m4;
} Rec_func_802B50D0_temp_v1_3;
typedef struct 
{
  char pad0[0x6];
  s16 m6;
  s16 m8;
  s16 mA;
  s32 mC;
  char pad10[0x6];
  s16 m16;
  s16 m18;
  s16 m1A;
  s32 m1C;
  char pad20[0x6];
  s16 m26;
  s16 m28;
  s16 m2A;
  s32 m2C;
  char pad30[0x6];
  s16 m36;
  s16 m38;
  s16 m3A;
  s32 m3C;
} Rec_func_802B50D0_temp_v0;
typedef struct 
{
  char pad0[0x34];
  u8 m34;
  u8 m35;
} Rec_func_802B50D0_D_8002C1B0;
typedef struct 
{
  char pad0[0x6];
  s16 m6;
  s16 m8;
  s16 mA;
  s32 mC;
} Rec_func_802B50D0_var_a1;
typedef struct 
{
  char pad0[0x6];
  s16 m6;
  s16 m8;
  s16 mA;
  s32 mC;
} Rec_func_802B50D0_temp_v1_6;
typedef struct 
{
  char pad0[0x6];
  s16 m6;
  s16 m8;
  s16 mA;
  s32 mC;
} Rec_func_802B50D0_temp_v1_7;
typedef struct 
{
  char pad0[0x6];
  s16 m6;
  s16 m8;
  s16 mA;
  s32 mC;
} Rec_func_802B50D0_temp_v1_8;
inline static f32 inline_fn(f32 *arg0, int arg1)
{
  return arg0[arg1];
}

void func_802B50D0(void *arg0)
{
  char sp18[0x18];
  f32 sp30[7];
  f32 sp4C[9];
  s32 sp7C[3];
  u8 sp88;
  s32 sp98;
  f32 spA8[9];
  f32 spD0[3];
  volatile int spE7;
  u8 spE8;
  u8 spF7;
  s32 spF8[3];
  f32 temp_f0;
  f32 temp_f0_2;
  f32 temp_f15;
  f32 temp_f15_2;
  f32 temp_f20;
  f32 temp_f22;
  f32 temp_f24;
  f32 temp_f2;
  f32 temp_f2_2;
  f32 temp_f2_3;
  f32 temp_f4;
  f32 temp_f4_2;
  f32 var_f20;
  f32 var_f21;
  f32 var_f23;
  s32 *var_v0;
  s32 temp_a0;
  s32 temp_v0_2;
  s32 temp_v1_4;
  s32 temp_v1_5;
  s32 var_s3;
  s32 var_s3_2;
  s32 var_s4;
  s32 var_s7;
  s32 var_v1;
  u8 var_s5;
  void *temp_s1;
  void *temp_s6;
  void *temp_v0;
  void *temp_v1;
  void *temp_v1_2;
  void *temp_v1_3;
  void *temp_v1_6;
  void *temp_v1_7;
  void *temp_v1_8;
  void *var_a1;
  void *var_s0;
  spA8[6] = *((f32 *) (((char *) (&D_2169F0)) + 0));
  spA8[7] = *((f32 *) (((char *) (&D_2169F0)) + 4));
  spA8[8] = *((f32 *) (((char *) (&D_2169F0)) + 8));
  sp30[3] = ((Rec_func_802B50D0_arg0 *) arg0)->m54;
  sp30[4] = ((Rec_func_802B50D0_arg0 *) arg0)->m58;
  sp30[5] = ((Rec_func_802B50D0_arg0 *) arg0)->m5C;
  sp7C[0] = func_802968C0(0x20, 0);
  sp30[0] = 0.0f;
  sp30[1] = *((f32 *) 0x216ACC);
  sp7C[2] = 0;
  sp7C[1] = 0;
  sp30[2] = ((Rec_func_802B50D0_arg0 *) arg0)->m8C;
  temp_f2 = *((f32 *) 0x216AD4);
  temp_f0 = (((Rec_func_802B50D0_arg0 *) arg0)->m30 * (*((f32 *) 0x216AD0))) / ((Rec_func_802B50D0_arg0 *) arg0)->m2C;
  if (temp_f2 <= temp_f0)
  {
    var_v1 = ((s32) (temp_f0 - temp_f2)) | 0x80000000;
    var_v0 = &D_8002C844;
  }
  else
  {
    var_v1 = (s32) temp_f0;
    var_v0 = (s32 *) 0x80030000;
  }
  temp_f20 = *((f32 *) 0x216AD8);
  sp88 = (u8) var_v1;
  sp98 = func_80296738(*var_v0);
  sp30[6] = func_802A65D0(arg0, temp_f20, 0x3F733333);
  temp_s1 = arg0 + 0x6C;
  do
  {
    func_802A5D00(temp_s1, sp4C);
  }
  while (0);
  func_8025DD7C(sp18, 2, 6, -1);
  sp30[2] = 0.0f;
  func_802A5D00(temp_s1, sp4C);
  if (!(((Rec_func_802B50D0_arg0 *) arg0)->m30 <= 0.0f))
  {
    temp_v0 = func_8021E37C(0x190);
    if (temp_v0 != NULL)
    {
      temp_s6 = ((Rec_func_802B50D0_arg0 *) arg0)->mC;
      var_s3 = ((Rec_func_802B50D0_temp_s6 *) temp_s6)->m0;
      if (var_s3 != 0)
      {
        spF8[1] = var_s3;
        if (var_s3 > 0)
        {
          spE8 = 0x13;
          spF8[0] = 0;
          spE7 = 0xA0;
          D_8002C1B0 = &D_80036B9C;
          var_f23 = 2.0f * ((Rec_func_802B50D0_arg0 *) arg0)->m8C;
          temp_f22 = temp_f20 / ((f32) spF8[1]);
          spF7 = (u8) (((s32) ((u8) var_v1)) / inline_fn(spF8, 1));
          do
          {
            do
            {
              do
              {
                var_s3 = 0;
              }
              while (0);
            }
            while (0);
          }
          while (0);
          if (4 != 0)
          {
            temp_f24 = *((f32 *) 0x216ADC);
            __repair_rows:
            {
              var_f21 = var_f23;
              var_f20 = 0.0f;
              var_s5 = sp88;
              spA8[6] = 0.0f;
              func_80239A94(var_f23);
              var_s7 = 0;
              if ((spF8[1] - 1) > 0)
              {
                var_s0 = temp_v0;
                spF8[2] = 0xC;
                var_s4 = 0;
                loop_goto_1:
                {
                  temp_f0_2 = spA8[6] + ((f32) (0x50 / inline_fn(spF8, 1)));
                  spA8[6] = temp_f0_2;
                  if (var_s3 == 0)
                  {
                    spD0[0] = ((temp_f0_2 * (*((f32 *) (((char *) (&D_8002D3C0)) + 0)))) + (inline_fn(spA8, 7) * (*((f32 *) (((char *) (&D_8002D3C0)) + 4))))) + (inline_fn(spA8, 8) * (*((f32 *) (((char *) (&D_8002D3C0)) + 8))));
                    spD0[1] = ((temp_f0_2 * (*((f32 *) (((char *) (&D_8002D3C0)) + 0xC)))) + (inline_fn(spA8, 7) * (*((f32 *) (((char *) (&D_8002D3C0)) + 0x10))))) + (spA8[8] * (*((f32 *) (((char *) (&D_8002D3C0)) + 0x14))));
                    spD0[2] = ((temp_f0_2 * (*((f32 *) (((char *) (&D_8002D3C0)) + 0x18)))) + (spA8[7] * (*((f32 *) (((char *) (&D_8002D3C0)) + 0x1C))))) + (inline_fn(spA8, 8) * (*((f32 *) (((char *) (&D_8002D3C0)) + 0x20))));
                    func_802A5D00(*((s32 **) (((char *) ((Rec_func_802B50D0_temp_s6 *) temp_s6)->m20) + 4)), sp4C);
                    temp_f15 = ((spD0[0] * inline_fn(sp4C, 0)) + (spD0[1] * inline_fn(sp4C, 1))) + (inline_fn(spD0, 2) * sp4C[2]);
                    temp_f2_2 = ((inline_fn(spD0, 0) * inline_fn(sp4C, 3)) + (inline_fn(spD0, 1) * sp4C[4])) + (spD0[2] * inline_fn(sp4C, 5));
                    temp_f4 = ((inline_fn(spD0, 0) * inline_fn(sp4C, 6)) + (inline_fn(spD0, 1) * inline_fn(sp4C, 7))) + (spD0[2] * sp4C[8]);
                    spA8[0] = temp_f15;
                    spA8[1] = temp_f2_2;
                    spA8[2] = temp_f4;
                    spA8[0] = temp_f15 + ((*(*((f32 **) (((char *) ((Rec_func_802B50D0_temp_s6 *) temp_s6)->m20) + 0)))) - ((Rec_func_802B50D0_arg0 *) arg0)->m54);
                    spA8[1] = temp_f2_2 + ((*((f32 *) (((char *) (*((f32 **) (((char *) ((Rec_func_802B50D0_temp_s6 *) temp_s6)->m20) + 0)))) + 4))) - ((Rec_func_802B50D0_arg0 *) arg0)->m58);
                    spA8[2] = temp_f4 + ((*((f32 *) (((char *) (*((f32 **) (((char *) ((Rec_func_802B50D0_temp_s6 *) temp_s6)->m20) + 0)))) + 8))) - ((Rec_func_802B50D0_arg0 *) arg0)->m5C);
                  }
                  else
                  {
                    spA8[0] = inline_fn(spA8, 3);
                    spA8[1] = spA8[4];
                    spA8[2] = spA8[5];
                  }
                  var_f21 += (f32) (0x168 / spF8[1]);
                  func_80239A94(var_f21);
                  spD0[0] = ((spA8[6] * (*((f32 *) (((char *) (&D_8002D3C0)) + 0)))) + (spA8[7] * (*((f32 *) (((char *) (&D_8002D3C0)) + 4))))) + (inline_fn(spA8, 8) * (*((f32 *) (((char *) (&D_8002D3C0)) + 8))));
                  spD0[1] = ((inline_fn(spA8, 6) * (*((f32 *) (((char *) (&D_8002D3C0)) + 0xC)))) + (spA8[7] * (*((f32 *) (((char *) (&D_8002D3C0)) + 0x10))))) + (inline_fn(spA8, 8) * (*((f32 *) (((char *) (&D_8002D3C0)) + 0x14))));
                  spD0[2] = ((inline_fn(spA8, 6) * (*((f32 *) (((char *) (&D_8002D3C0)) + 0x18)))) + (spA8[7] * (*((f32 *) (((char *) (&D_8002D3C0)) + 0x1C))))) + (inline_fn(spA8, 8) * (*((f32 *) (((char *) (&D_8002D3C0)) + 0x20))));
                  func_802A5D00((*((s32 **) (((char *) ((Rec_func_802B50D0_temp_s6 *) temp_s6)->m20) + 4))) + spF8[2], sp4C);
                  temp_f2_3 = ((inline_fn(spD0, 0) * inline_fn(sp4C, 0)) + (spD0[1] * sp4C[1])) + (inline_fn(spD0, 2) * inline_fn(sp4C, 2));
                  temp_f15_2 = ((inline_fn(spD0, 0) * sp4C[3]) + (inline_fn(spD0, 1) * inline_fn(sp4C, 4))) + (spD0[2] * sp4C[5]);
                  temp_f4_2 = ((inline_fn(spD0, 0) * inline_fn(sp4C, 6)) + (inline_fn(spD0, 1) * inline_fn(sp4C, 7))) + (spD0[2] * inline_fn(sp4C, 8));
                  spA8[3] = temp_f2_3;
                  spA8[4] = temp_f15_2;
                  spA8[5] = temp_f4_2;
                  spA8[3] = temp_f2_3 + ((*((f32 *) (((char *) (var_s4 + (*((f32 **) (((char *) ((Rec_func_802B50D0_temp_s6 *) temp_s6)->m20) + 0))))) + 0xC))) - ((Rec_func_802B50D0_arg0 *) arg0)->m54);
                  spA8[4] = temp_f15_2 + ((*((f32 *) (((char *) (var_s4 + (*((f32 **) (((char *) ((Rec_func_802B50D0_temp_s6 *) temp_s6)->m20) + 0))))) + 0x10))) - ((Rec_func_802B50D0_arg0 *) arg0)->m58);
                  spA8[5] = temp_f4_2 + ((*((f32 *) (((char *) (var_s4 + (*((f32 **) (((char *) ((Rec_func_802B50D0_temp_s6 *) temp_s6)->m20) + 0))))) + 0x14))) - ((Rec_func_802B50D0_arg0 *) arg0)->m5C);
                  ((Rec_func_802B50D0_var_s0 *) var_s0)->m0 = (s16) ((s32) inline_fn(spA8, 0));
                  ((Rec_func_802B50D0_var_s0 *) var_s0)->m2 = (s16) ((s32) (inline_fn(spA8, 1) + temp_f24));
                  ((Rec_func_802B50D0_var_s0 *) var_s0)->m4 = (s16) ((s32) spA8[2]);
                  ((Rec_func_802B50D0_var_s0 *) var_s0)->m10 = (s16) ((s32) spA8[0]);
                  temp_v1 = var_s0 + 0x10;
                  var_s5 -= spF7;
                  ((Rec_func_802B50D0_temp_v1 *) temp_v1)->m2 = (s16) ((s32) (inline_fn(spA8, 1) - temp_f24));
                  ((Rec_func_802B50D0_temp_v1 *) temp_v1)->m4 = (s16) ((s32) spA8[2]);
                  ((Rec_func_802B50D0_var_s0 *) var_s0)->m20 = (s16) ((s32) spA8[3]);
                  var_s3 += 1;
                  var_s7 += 4;
                  temp_v1_2 = var_s0 + 0x20;
                  ((Rec_func_802B50D0_temp_v1_2 *) temp_v1_2)->m2 = (s16) ((s32) (inline_fn(spA8, 4) - temp_f24));
                  var_f20 += temp_f22;
                  ((Rec_func_802B50D0_temp_v1_2 *) temp_v1_2)->m4 = (s16) ((s32) inline_fn(spA8, 5));
                  temp_v1_3 = var_s0 + 0x30;
                  ((Rec_func_802B50D0_var_s0 *) var_s0)->m30 = (s16) ((s32) spA8[3]);
                  spF8[2] += 0xC;
                  ((Rec_func_802B50D0_temp_v1_3 *) temp_v1_3)->m2 = (s16) ((s32) (spA8[4] + temp_f24));
                  var_s4 += 0xC;
                  ((Rec_func_802B50D0_temp_v1_3 *) temp_v1_3)->m4 = (s16) ((s32) inline_fn(spA8, 5));
                  var_s0 += 0x40;
                }

                if (var_s3 < (spF8[1] - 1))
                {
                  goto loop_goto_1;
                }
              }
              if (var_s7 != 0)
              {
                ((Rec_func_802B50D0_temp_v0 *) temp_v0)->m6 = 0;
                ((Rec_func_802B50D0_temp_v0 *) temp_v0)->m8 = 0;
                temp_v1_4 = var_s5 & 0xFF;
                ((Rec_func_802B50D0_temp_v0 *) temp_v0)->mC = temp_v1_4;
                ((Rec_func_802B50D0_temp_v0 *) temp_v0)->m16 = 0;
                ((Rec_func_802B50D0_temp_v0 *) temp_v0)->mA = (s16) (((s32) (var_f20 * ((f32) ((Rec_func_802B50D0_D_8002C1B0 *) D_8002C1B0)->m35))) << 6);
                ((Rec_func_802B50D0_temp_v0 *) temp_v0)->m18 = (s16) (((Rec_func_802B50D0_D_8002C1B0 *) D_8002C1B0)->m34 << 6);
                ((Rec_func_802B50D0_temp_v0 *) temp_v0)->m1C = temp_v1_4;
                ((Rec_func_802B50D0_temp_v0 *) temp_v0)->m26 = 0;
                var_s5 -= spF7;
                ((Rec_func_802B50D0_temp_v0 *) temp_v0)->m1A = (s16) (((s32) (var_f20 * ((f32) ((Rec_func_802B50D0_D_8002C1B0 *) D_8002C1B0)->m35))) << 6);
                var_f20 += temp_f22;
                ((Rec_func_802B50D0_temp_v0 *) temp_v0)->m28 = (s16) (((Rec_func_802B50D0_D_8002C1B0 *) D_8002C1B0)->m34 << 6);
                temp_v1_5 = (((spE7 << 0x18) + (spE8 << 0x10)) + ((0xFF & 0xFF) << 8)) + (var_s5 & 0xFF);
                ((Rec_func_802B50D0_temp_v0 *) temp_v0)->m2C = temp_v1_5;
                ((Rec_func_802B50D0_temp_v0 *) temp_v0)->m36 = 0;
                ((Rec_func_802B50D0_temp_v0 *) temp_v0)->m38 = 0;
                ((Rec_func_802B50D0_temp_v0 *) temp_v0)->m2A = (s16) (((s32) (var_f20 * ((f32) ((Rec_func_802B50D0_D_8002C1B0 *) D_8002C1B0)->m35))) << 6);
                ((Rec_func_802B50D0_temp_v0 *) temp_v0)->m3C = temp_v1_5;
                ((Rec_func_802B50D0_temp_v0 *) temp_v0)->m3A = (s16) (((s32) (var_f20 * ((f32) ((Rec_func_802B50D0_D_8002C1B0 *) D_8002C1B0)->m35))) << 6);
              }
              var_s3_2 = 4;
              if (var_s7 > 4)
              {
                var_a1 = temp_v0 + 0x40;
                do
                {
                  ((Rec_func_802B50D0_var_a1 *) var_a1)->m6 = 0;
                  ((Rec_func_802B50D0_var_a1 *) var_a1)->m8 = 0;
                  temp_v1_6 = var_a1 + 0x10;
                  temp_a0 = (((spE7 << 0x18) + (0x13 << 0x10)) + ((0xFF & 0xFF) << 8)) + (var_s5 & 0xFF);
                  ((Rec_func_802B50D0_var_a1 *) var_a1)->mC = temp_a0;
                  ((Rec_func_802B50D0_var_a1 *) var_a1)->mA = (s16) (((s32) (var_f20 * ((f32) ((Rec_func_802B50D0_D_8002C1B0 *) D_8002C1B0)->m35))) << 6);
                  ((Rec_func_802B50D0_temp_v1_6 *) temp_v1_6)->m6 = 0;
                  ((Rec_func_802B50D0_temp_v1_6 *) temp_v1_6)->m8 = (s16) (((Rec_func_802B50D0_D_8002C1B0 *) D_8002C1B0)->m34 << 6);
                  ((Rec_func_802B50D0_temp_v1_6 *) temp_v1_6)->mC = temp_a0;
                  ((Rec_func_802B50D0_temp_v1_6 *) temp_v1_6)->mA = (s16) (((s32) (var_f20 * ((f32) ((Rec_func_802B50D0_D_8002C1B0 *) D_8002C1B0)->m35))) << 6);
                  temp_v1_7 = var_a1 + 0x20;
                  ((Rec_func_802B50D0_temp_v1_7 *) temp_v1_7)->m6 = 0;
                  var_f20 += temp_f22;
                  ((Rec_func_802B50D0_temp_v1_7 *) temp_v1_7)->m8 = (s16) (((Rec_func_802B50D0_D_8002C1B0 *) D_8002C1B0)->m34 << 6);
                  ((Rec_func_802B50D0_temp_v1_7 *) temp_v1_7)->mC = temp_a0;
                  ((Rec_func_802B50D0_temp_v1_7 *) temp_v1_7)->mA = (s16) (((s32) (var_f20 * ((f32) ((Rec_func_802B50D0_D_8002C1B0 *) D_8002C1B0)->m35))) << 6);
                  temp_v1_8 = var_a1 + 0x30;
                  ((Rec_func_802B50D0_temp_v1_8 *) temp_v1_8)->m6 = 0;
                  ((Rec_func_802B50D0_temp_v1_8 *) temp_v1_8)->m8 = 0;
                  var_s3_2 += 4;
                  var_a1 += 0x40;
                  ((Rec_func_802B50D0_temp_v1_8 *) temp_v1_8)->mC = temp_a0;
                  ((Rec_func_802B50D0_temp_v1_8 *) temp_v1_8)->mA = (s16) (((s32) (var_f20 * ((f32) ((Rec_func_802B50D0_D_8002C1B0 *) D_8002C1B0)->m35))) << 6);
                  var_s5 -= spF7;
                }
                while (var_s3_2 < var_s7);
              }
              spF8[0] += 1;
              func_80222D10(temp_v0, var_s7, 4, D_8002C1B0, arg0 + 0x54);
              var_f23 += (f32) (0x168 / 4);
            }

            if (spF8[0] < 4)
            {
              goto __repair_rows;
            }
          }
        }
      }
    }
  }
}

