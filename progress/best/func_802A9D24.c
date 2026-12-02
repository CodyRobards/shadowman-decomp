void *func_8021E37C(s32);
s32 func_80222D10(void *, u32, s32, void *, void *);
s32 func_8025DCDC(s32, s32, s32, s32);
s32 func_8025DD7C(s32 *, s32, s32, s32);
void *func_80296738(s32);
s32 func_802968C0(s32, s32);
s32 func_802A5D00(void *, s32 *);
f32 func_802A65D0(void *, s32, s32);
extern void *D_8002C1B0;
extern s32 D_8002C7A4;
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
  char pad60[0x28];
  f32 m88;
} Rec_func_802A9D24_arg0;
typedef struct 
{
  s32 m0;
  char pad4[0x1C];
  void *m20;
} Rec_func_802A9D24_temp_t1;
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
} Rec_func_802A9D24_var_a0_2;
typedef struct 
{
  char pad0[0x2];
  s16 m2;
  s16 m4;
} Rec_func_802A9D24_temp_v1;
typedef struct 
{
  char pad0[0x2];
  s16 m2;
  s16 m4;
} Rec_func_802A9D24_temp_v1_2;
typedef struct 
{
  char pad0[0x2];
  s16 m2;
  s16 m4;
} Rec_func_802A9D24_temp_v1_3;
typedef struct 
{
  char pad0[0x6];
  s16 m6;
  s16 m8;
  s16 mA;
  s8 mC;
  s8 mD;
  s8 mE;
  s8 mF;
} Rec_func_802A9D24_var_a2_2;
typedef struct 
{
  char pad0[0x34];
  u8 m34;
  u8 m35;
} Rec_func_802A9D24_D_8002C1B0;
typedef struct 
{
  char pad0[0x6];
  s16 m6;
  s16 m8;
  s16 mA;
  s8 mC;
  s8 mD;
  s8 mE;
  s8 mF;
} Rec_func_802A9D24_temp_v1_4;
typedef struct 
{
  char pad0[0x6];
  s16 m6;
  s16 m8;
  s16 mA;
  s8 mC;
  s8 mD;
  s8 mE;
  s8 mF;
} Rec_func_802A9D24_temp_v1_5;
typedef struct 
{
  char pad0[0x6];
  s16 m6;
  s16 m8;
  s16 mA;
  s8 mC;
  s8 mD;
  s8 mE;
  s8 mF;
} Rec_func_802A9D24_temp_a0;
void func_802A9D24(void *arg0)
{
  char sp18[0x18];
  f32 sp30[7];
  s32 sp4C;
  s32 sp7C[3];
  s8 sp88;
  void *sp98;
  f32 spA8[3];
  f32 spB8[3];
  u8 spCF;
  u8 spD7;
  u8 spDF;
  f32 temp_f0;
  f32 temp_f0_2;
  f32 temp_f0_3;
  f32 temp_f0_4;
  f32 temp_f0_5;
  f32 temp_f0_6;
  f32 temp_f0_7;
  f32 temp_f0_8;
  f32 temp_f2;
  f32 temp_f7;
  f32 temp_f7_2;
  f32 temp_f7_3;
  f32 temp_f7_4;
  f32 var_f3;
  s32 temp_a3;
  s32 var_a0;
  s32 var_a0_3;
  s32 var_a0_4;
  s32 var_a1;
  s32 var_a2;
  s32 var_a3;
  s32 var_t2;
  s32 var_t3;
  s32 var_t4;
  s32 var_t6;
  s32 var_t7;
  s32 var_t8;
  s32 var_t9;
  s32 var_v1;
  u32 var_s1;
  u32 var_t0;
  u32 var_t0_2;
  void *temp_a0;
  void *temp_t1;
  void *temp_v0;
  void *temp_v0_2;
  void *temp_v0_3;
  void *temp_v1;
  void *temp_v1_2;
  void *temp_v1_3;
  void *temp_v1_4;
  void *temp_v1_5;
  void *var_a0_2;
  void *var_a2_2;
  float temp;
  int late_zero;
  s32 __repair_narrow_var_t8;
  temp_v0 = func_80296738(D_8002C7A4);
  sp98 = temp_v0;
  if (temp_v0 != NULL)
  {
    temp_v0_2 = func_8021E37C(0x258);
    if (temp_v0_2 != NULL)
    {
      sp30[3] = ((Rec_func_802A9D24_arg0 *) arg0)->m54;
      sp30[4] = ((Rec_func_802A9D24_arg0 *) arg0)->m58;
      sp30[5] = ((Rec_func_802A9D24_arg0 *) arg0)->m5C;
      sp7C[0] = func_802968C0(0x16, 0);
      temp = 0.0f;
      sp30[2] = temp;
      sp30[0] = temp;
      sp7C[2] = 0;
      sp7C[1] = 0;
      sp88 = 0xFF;
      sp30[1] = ((Rec_func_802A9D24_arg0 *) arg0)->m88;
      sp30[6] = func_802A65D0(arg0, 0x3F800000, 0x3F733333);
      func_802A5D00(arg0 + 0x6C, &sp4C);
      temp_f0 = (((Rec_func_802A9D24_arg0 *) arg0)->m30 / ((Rec_func_802A9D24_arg0 *) arg0)->m2C) * (*((f32 *) 0x216444));
      temp_f7 = *((f32 *) 0x216448);
      if (!(temp_f7 <= temp_f0))
      {
        var_a0 = ((s32) temp_f0) & 0xFF;
      }
      else
      {
        var_a0 = (((s32) (temp_f0 - temp_f7)) | 0x80000000) & 0xFF;
      }
      if (var_a0 != 0)
      {
        func_8025DCDC(var_a0, var_a0, var_a0, var_a0);
        func_8025DD7C(sp18, 6, 0x46, -1);
      }
      temp_v0_3 = func_80296738(0xC);
      D_8002C1B0 = temp_v0_3;
      if (temp_v0_3 != NULL)
      {
        temp_t1 = ((Rec_func_802A9D24_arg0 *) arg0)->mC;
        if (temp_t1 != NULL)
        {
          temp_a3 = ((Rec_func_802A9D24_temp_t1 *) temp_t1)->m0 - 1;
          var_t0 = 0;
          late_zero = 0;
          if (temp_a3 > late_zero)
          {
            spA8[0] = (*(*((f32 **) (((char *) ((Rec_func_802A9D24_temp_t1 *) temp_t1)->m20) + 0)))) - ((Rec_func_802A9D24_arg0 *) arg0)->m54;
            spA8[1] = (*((f32 *) (((char *) (*((f32 **) (((char *) ((Rec_func_802A9D24_temp_t1 *) temp_t1)->m20) + 0)))) + 4))) - ((Rec_func_802A9D24_arg0 *) arg0)->m58;
            spA8[2] = (*((f32 *) (((char *) (*((f32 **) (((char *) ((Rec_func_802A9D24_temp_t1 *) temp_t1)->m20) + 0)))) + 8))) - ((Rec_func_802A9D24_arg0 *) arg0)->m5C;
            spB8[0] = (*(*((f32 **) (((char *) ((Rec_func_802A9D24_temp_t1 *) temp_t1)->m20) + 4)))) - ((Rec_func_802A9D24_arg0 *) arg0)->m54;
            spB8[1] = (*((f32 *) (((char *) (*((f32 **) (((char *) ((Rec_func_802A9D24_temp_t1 *) temp_t1)->m20) + 4)))) + 4))) - ((Rec_func_802A9D24_arg0 *) arg0)->m58;
            var_s1 = 0;
            spB8[2] = (*((f32 *) (((char *) (*((f32 **) (((char *) ((Rec_func_802A9D24_temp_t1 *) temp_t1)->m20) + 4)))) + 8))) - ((Rec_func_802A9D24_arg0 *) arg0)->m5C;
            if (temp_a3 != 0)
            {
              var_a0_2 = temp_v0_2;
              var_a1 = 0;
              do
              {
                ((Rec_func_802A9D24_var_a0_2 *) var_a0_2)->m0 = (s16) ((s32) spA8[0]);
                ((Rec_func_802A9D24_var_a0_2 *) var_a0_2)->m2 = (s16) ((s32) spA8[1]);
                ((Rec_func_802A9D24_var_a0_2 *) var_a0_2)->m4 = (s16) ((s32) spA8[2]);
                ((Rec_func_802A9D24_var_a0_2 *) var_a0_2)->m10 = (s16) ((s32) spB8[0]);
                temp_v1 = var_a0_2 + 0x10;
                ((Rec_func_802A9D24_temp_v1 *) temp_v1)->m2 = (s16) ((s32) spB8[1]);
                ((Rec_func_802A9D24_temp_v1 *) temp_v1)->m4 = (s16) ((s32) spB8[2]);
                temp_f0_2 = (*((f32 *) (((char *) (var_a1 + (*((f32 **) (((char *) ((Rec_func_802A9D24_temp_t1 *) temp_t1)->m20) + 0))))) + 0xC))) - ((Rec_func_802A9D24_arg0 *) arg0)->m54;
                spA8[0] = temp_f0_2;
                temp_f0_3 = (*((f32 *) (((char *) (var_a1 + (*((f32 **) (((char *) ((Rec_func_802A9D24_temp_t1 *) temp_t1)->m20) + 0))))) + 0x10))) - ((Rec_func_802A9D24_arg0 *) arg0)->m58;
                spA8[1] = temp_f0_3;
                temp_f0_4 = (*((f32 *) (((char *) (var_a1 + (*((f32 **) (((char *) ((Rec_func_802A9D24_temp_t1 *) temp_t1)->m20) + 0))))) + 0x14))) - ((Rec_func_802A9D24_arg0 *) arg0)->m5C;
                spA8[2] = temp_f0_4;
                temp_f2 = (*((f32 *) (((char *) (var_a1 + (*((f32 **) (((char *) ((Rec_func_802A9D24_temp_t1 *) temp_t1)->m20) + 4))))) + 0xC))) - ((Rec_func_802A9D24_arg0 *) arg0)->m54;
                spB8[0] = temp_f2;
                temp_f0_5 = (*((f32 *) (((char *) (var_a1 + (*((f32 **) (((char *) ((Rec_func_802A9D24_temp_t1 *) temp_t1)->m20) + 4))))) + 0x10))) - ((Rec_func_802A9D24_arg0 *) arg0)->m58;
                spB8[1] = temp_f0_5;
                var_t0 += 1;
                spB8[2] = (*((f32 *) (((char *) (var_a1 + (*((f32 **) (((char *) ((Rec_func_802A9D24_temp_t1 *) temp_t1)->m20) + 4))))) + 0x14))) - ((Rec_func_802A9D24_arg0 *) arg0)->m5C;
                ((Rec_func_802A9D24_var_a0_2 *) var_a0_2)->m20 = (s16) ((s32) temp_f2);
                temp_v1_2 = var_a0_2 + 0x20;
                ((Rec_func_802A9D24_temp_v1_2 *) temp_v1_2)->m2 = (s16) ((s32) temp_f0_5);
                var_s1 += 4;
                ((Rec_func_802A9D24_temp_v1_2 *) temp_v1_2)->m4 = (s16) ((s32) spB8[2]);
                var_a1 += 0xC;
                ((Rec_func_802A9D24_var_a0_2 *) var_a0_2)->m30 = (s16) ((s32) temp_f0_2);
                temp_v1_3 = var_a0_2 + 0x30;
                ((Rec_func_802A9D24_temp_v1_3 *) temp_v1_3)->m2 = (s16) ((s32) temp_f0_3);
                ((Rec_func_802A9D24_temp_v1_3 *) temp_v1_3)->m4 = (s16) ((s32) temp_f0_4);
                var_a0_2 += 0x40;
              }
              while (var_t0 < ((u32) temp_a3));
            }
            temp_f0_6 = (((Rec_func_802A9D24_arg0 *) arg0)->m30 / ((Rec_func_802A9D24_arg0 *) arg0)->m2C) * (*((f32 *) 0x21644C));
            var_f3 = 0.0f;
            temp_f7_2 = *((f32 *) 0x216450);
            var_a0_3 = (u32) temp_f0_6;
            temp_f0_7 = (((Rec_func_802A9D24_arg0 *) arg0)->m30 / ((Rec_func_802A9D24_arg0 *) arg0)->m2C) * (*((f32 *) 0x216458));
            temp_f7_3 = *((f32 *) 0x21645C);
            var_t4 = var_a0_3;
            if (!(temp_f7_3 <= temp_f0_7))
            {
              var_v1 = (s32) temp_f0_7;
            }
            else
            {
              var_v1 = (s32) (temp_f0_7 - temp_f7_3); var_v1 = var_v1 | 0x80000000;
            }
            temp_f0_8 = (((Rec_func_802A9D24_arg0 *) arg0)->m30 / ((Rec_func_802A9D24_arg0 *) arg0)->m2C) * (*((f32 *) 0x216460));
            temp_f7_4 = *((f32 *) 0x216464);
            var_t3 = var_v1;
            if (!(temp_f7_4 <= temp_f0_8))
            {
              var_a2 = (s32) temp_f0_8;
              var_a0_4 = var_t4 & 0xFF;
            }
            else
            {
              var_a2 = (s32) (temp_f0_8 - temp_f7_4); var_a2 = var_a2 | 0x80000000;
              var_a0_4 = var_t4 & 0xFF;
            }
            var_t2 = var_a2;
            var_t6 = var_t4;
            var_a3 = var_a2;
            var_t9 = 0;
            var_t8 = 0;
            var_t0_2 = 0;
            spDF = (u8) (var_a0_4 / temp_a3);
            spD7 = (u8) (((s32) (var_t3 & 0xFF)) / temp_a3);
            var_t7 = var_t3;
            spCF = (u8) (((s32) (var_t2 & 0xFF)) / temp_a3);
            if (var_s1 != 0)
            {
              var_a2_2 = temp_v0_2;
              do
              {
                if (var_t0_2 == 1)
                {
                  var_t9 = var_t3;
                  var_t8 = var_t4;
                  var_a3 = var_t2;
                }
                ((Rec_func_802A9D24_var_a2_2 *) var_a2_2)->m6 = 0;
                ((Rec_func_802A9D24_var_a2_2 *) var_a2_2)->m8 = 0;
                temp_v1_4 = var_a2_2 + 0x10;
                ((Rec_func_802A9D24_var_a2_2 *) var_a2_2)->mC = 0;
                __repair_narrow_var_t8 = (s8) var_t8;
                ((Rec_func_802A9D24_var_a2_2 *) var_a2_2)->mD = __repair_narrow_var_t8;
                ((Rec_func_802A9D24_var_a2_2 *) var_a2_2)->mE = (s8) var_t9;
                ((Rec_func_802A9D24_var_a2_2 *) var_a2_2)->mF = (s8) var_a3;
                ((Rec_func_802A9D24_var_a2_2 *) var_a2_2)->mA = (s16) (((s32) (var_f3 * ((f32) ((Rec_func_802A9D24_D_8002C1B0 *) D_8002C1B0)->m35))) << 6);
                ((Rec_func_802A9D24_temp_v1_4 *) temp_v1_4)->m6 = 0;
                ((Rec_func_802A9D24_temp_v1_4 *) temp_v1_4)->m8 = (s16) (((Rec_func_802A9D24_D_8002C1B0 *) D_8002C1B0)->m34 << 6);
                ((Rec_func_802A9D24_temp_v1_4 *) temp_v1_4)->mC = 0;
                ((Rec_func_802A9D24_temp_v1_4 *) temp_v1_4)->mD = __repair_narrow_var_t8;
                ((Rec_func_802A9D24_temp_v1_4 *) temp_v1_4)->mE = (s8) var_t9;
                ((Rec_func_802A9D24_temp_v1_4 *) temp_v1_4)->mF = (s8) var_a3;
                ((Rec_func_802A9D24_temp_v1_4 *) temp_v1_4)->mA = (s16) (((s32) (var_f3 * ((f32) ((Rec_func_802A9D24_D_8002C1B0 *) D_8002C1B0)->m35))) << 6);
                var_f3 += *((f32 *) 0x216454);
                if (var_t0_2 == (((Rec_func_802A9D24_temp_t1 *) temp_t1)->m0 - 2))
                {
                  var_t7 = 0;
                  var_t6 = 0;
                  var_a3 = 0;
                }
                temp_v1_5 = var_a2_2 + 0x20;
                temp_a0 = var_a2_2 + 0x30;
                var_a2_2 += 0x40;
                var_t0_2 += 4;
                ((Rec_func_802A9D24_temp_v1_5 *) temp_v1_5)->m6 = 0;
                var_t4 -= spDF;
                ((Rec_func_802A9D24_temp_v1_5 *) temp_v1_5)->m8 = (s16) (((Rec_func_802A9D24_D_8002C1B0 *) D_8002C1B0)->m34 << 6);
                var_t3 -= spD7;
                ((Rec_func_802A9D24_temp_v1_5 *) temp_v1_5)->mC = 0;
                ((Rec_func_802A9D24_temp_v1_5 *) temp_v1_5)->mD = (s8) var_t6;
                ((Rec_func_802A9D24_temp_v1_5 *) temp_v1_5)->mE = (s8) var_t7;
                ((Rec_func_802A9D24_temp_v1_5 *) temp_v1_5)->mF = (s8) var_a3;
                ((Rec_func_802A9D24_temp_v1_5 *) temp_v1_5)->mA = (s16) (((s32) (var_f3 * ((f32) ((Rec_func_802A9D24_D_8002C1B0 *) D_8002C1B0)->m35))) << 6);
                ((Rec_func_802A9D24_temp_a0 *) temp_a0)->m6 = 0;
                ((Rec_func_802A9D24_temp_a0 *) temp_a0)->m8 = 0;
                ((Rec_func_802A9D24_temp_a0 *) temp_a0)->mC = 0;
                ((Rec_func_802A9D24_temp_a0 *) temp_a0)->mD = (s8) var_t6;
                ((Rec_func_802A9D24_temp_a0 *) temp_a0)->mE = (s8) var_t7;
                ((Rec_func_802A9D24_temp_a0 *) temp_a0)->mF = (s8) var_a3;
                ((Rec_func_802A9D24_temp_a0 *) temp_a0)->mA = (s16) (((s32) (var_f3 * ((f32) ((Rec_func_802A9D24_D_8002C1B0 *) D_8002C1B0)->m35))) << 6);
                var_t2 -= spCF;
              }
              while (var_t0_2 < var_s1);
            }
            func_80222D10(temp_v0_2, var_s1, 4, D_8002C1B0 + 0x30, arg0 + 0x54);
          }
        }
      }
    }
  }
}

