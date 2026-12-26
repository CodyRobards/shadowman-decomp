#define sp18 (sp[0])
#define sp1C (sp[1])
#define sp28 (sp[4])
#define sp30 (sp[6])
#define sp38 (sp[8])
#define sp3C (sp[9])
#define sp40 (sp[10])
void func_80236A18(void *, void *, f32 *);
void func_80239A3C(f32);
void func_80239FCC(void *, void *, void *);
void func_8023A0DC(f32, f32, f32, void *, void *);
extern s32 D_212078;
extern s32 D_8002D390;
extern s32 D_8002D420;
extern s16 D_80044EC6;
extern s32 D_800458F0;
extern void *D_8006A4FC;
extern u8 D_80075568[];
extern s32 D_80075574;
inline static float inline_fn(u8 *arg0, u8 *arg1)
{
  return (*((f32 *) (arg0 + 0x2C))) - (*((f32 *) (arg1 + 0x8)));
}

inline static f32 inline_fn2(void *arg0)
{
  return *((f32 *) (((s8 *) arg0) + 0x10));
}

inline static s8 *inline_fn23(void *arg0)
{
  return (s8 *) arg0;
}

void func_802BB6C4(void *arg0)
{
  s32 *__base_D_80075574;
  s32 *__base_D_212078;
  u8 *base_D_80075568 = D_80075568;
  f32 sp[12];
  f32 temp_fv0;
  f32 temp_fv0_2;
  f32 temp_fv0_5;
  f32 temp_fv0_6;
  f32 temp_fv0f;
  f32 temp_fv1_2;
  f32 angle;
  f32 temp_fv0_3;
  s32 temp_a0;
  void *temp_s0;
  void *temp_s1;
  void *temp_s2;
  void *temp_v1;
  f32 temp, dx, dz, bx;
  bx = *((f32 *) (base_D_80075568 + 0x24));
  temp_s2 = *((void **) (((s8 *) arg0) + 8));
  temp_s1 = *((void **) (((s8 *) temp_s2) + 0x6C));
  temp_fv1_2 = bx - (*((f32 *) (((s8 *) D_8006A4FC) + 0x24)));
  bx = *((f32 *) (base_D_80075568 + 0x2C));
  bx -= *((f32 *) (((s8 *) D_8006A4FC) + 0x2C));
  temp = bx * bx;
  __base_D_212078 = &D_212078;
  bx = (*((f32 *) (base_D_80075568 + 0x28))) - ((*((f32 *) (((s8 *) D_8006A4FC) + 0x28))) + (*((f32 *) (((s8 *) (((*((u8 *) (((s8 *) temp_s1) + 0x40))) * 0x6C) + ((u8 *) __base_D_212078))) + 0x38))));
  temp_fv0f = ((temp_fv1_2 * temp_fv1_2) + temp) + (bx * bx);
  if (!((*((s32 *) (((s8 *) temp_s1) + 0x48))) & 0x80))
  {
    func_80236A18(base_D_80075568 + 0x24, temp_s2 + 0x24, &sp18);
    *((f32 *) (((s8 *) temp_s1) + 0x84)) = sp1C;
    if (temp_fv0f != 0.0f)
    {
      f32 temp_fv1_a1;
      __repair_rows: {
        u8 *target = D_8006A4FC;
        *((f32 *) (((s8 *) temp_s1) + 0x80)) = temp_fv0f; temp_fv1_2 = (*((f32 *) (base_D_80075568 + 0x24))) - (*((f32 *) (target + 0x0))); temp_fv1_2 = temp_fv1_2 * temp_fv1_2; bx = *((f32 *) (base_D_80075568 + 0x2C)); bx -= *((f32 *) (target + 0x8)); temp = bx * bx; temp_v1 = ((u8 *) __base_D_212078) + (18 * ((*((u8 *) (((s8 *) temp_s1) + 0x40))) * 6)); temp_fv1_a1 = (*((f32 *) (base_D_80075568 + 0x28))) - ((*((f32 *) (target + 0x28))) + (*((f32 *) (((s8 *) temp_v1) + 0x38))));
      }
if (0) { do { goto __repair_rows; } while (0); }
      temp_fv1_a1 *= temp_fv1_a1;
      temp_fv0_3 = *((f32 *) (((s8 *) temp_v1) + 0x28));
      temp_fv0f = (temp_fv1_2 + temp) + temp_fv1_a1;
      if ((temp_fv0f < (temp_fv0_3 * temp_fv0_3)) && ((temp_a0 = *((s32 *) (((s8 *) temp_s1) + 0x44)), (temp_a0 & 2) != 0)))
      {
        temp_fv0_2 = inline_fn2(temp_v1);
        if (temp_fv0f < (temp_fv0_2 * temp_fv0_2))
        {
          *((s32 *) (((s8 *) temp_s1) + 0x44)) = (s32) (temp_a0 | 0x800000);
        }
        if ((*((s32 *) (((s8 *) temp_s1) + 0x44))) & 0x80)
        {
          if (D_8002D420 & 2)
          {
            temp_fv1_2 = ((*((f32 *) (base_D_80075568 + 0x1C))) + (*((f32 *) 0x217FA8))) - sp1C;
            temp_fv1_2 += *((f32 *) 0x217FA8);
            if (temp_fv1_2 < 0.0f)
            {
              temp_fv1_2 = temp_fv1_2 + (*((f32 *) 0x217FAC));
            }
            temp_fv0_5 = *((f32 *) 0x217FB0);
            if (temp_fv0_5 < temp_fv1_2)
            {
              temp_fv1_2 -= temp_fv0_5;
            }
            if ((*((f32 *) 0x217FB4)) < temp_fv1_2)
            {
              angle = sp1C - (*((f32 *) 0x217FB8));
            }
            else
            {
              angle = sp1C + (*((f32 *) 0x217FBC));
            }
          }
          else
          {
            do
            {
              temp_fv1_2 = (*((f32 *) (base_D_80075568 + 0x1C))) - sp1C;
              temp_fv1_2 += *((f32 *) 0x217FC0);
              if (temp_fv1_2 < 0.0f)
              {
                temp_fv1_2 += *((f32 *) 0x217FC4);
              }
              if (1)
              {
                temp_fv0_6 = *((f32 *) 0x217FC8);
              }
              if (temp_fv0_6 < temp_fv1_2)
              {
                temp_fv1_2 -= temp_fv0_6;
              }
            }
            while (0);
            if ((*((f32 *) 0x217FCC)) < temp_fv1_2)
            {
              angle = sp1C - (*((f32 *) 0x217FD0));
            }
            else
            {
              angle = sp1C + (*((f32 *) 0x217FD4));
            }
          }
          *((volatile f32 *) (&sp1C)) = angle;
          func_80239A3C(*((volatile f32 *) (&sp1C)));
          if (D_800458F0 == 0)
          {
            __base_D_80075574 = &D_80075574;
            func_80239FCC(__base_D_80075574, &sp28, &D_8002D390);
            func_8023A0DC(0.0f, 0.0f, -4.0f, &sp38, &D_8002D390);
            temp_s0 = __base_D_80075574 - 0x3;
            *((f32 *) (((s8 *) temp_s0) - (-0xC))) = (f32) ((*((f32 *) (((s8 *) temp_s0) + 0xC))) + sp38);
            *((f32 *) (((s8 *) temp_s0) + 0x14)) = (f32) ((*((f32 *) (((s8 *) temp_s0) + 0x14))) + sp40);
            if ((*((f32 *) (((s8 *) temp_s0) + 0x10))) > 0.0f)
            {
              *((f32 *) (((s8 *) temp_s0) + 0x10)) = 0.0f;
            }
            if (D_80044EC6 == 0)
            {
              *((f32 *) (((s8 *) temp_s0) + 0x14)) = 0.0f;
              *((f32 *) (inline_fn23(temp_s0) + 0xC)) = 0.0f;
            }
            if ((*((u8 *) (((s8 *) temp_s1) + 0x3C))) != 3)
            {
              func_80239A3C(sp1C + (*((f32 *) 0x217FD8)));
              func_80239FCC(temp_s2 + 0xC, &sp28, &D_8002D390);
              if (sp30 > (*((f32 *) 0x217FDC)))
              {
                func_8023A0DC(0.0f, 0.0f, -5.0f, &sp38, &D_8002D390);
                *((f32 *) (((s8 *) temp_s2) + 0xC)) = (f32) ((*((f32 *) (((s8 *) temp_s2) + 0xC))) + sp38);
                *((f32 *) (((s8 *) temp_s2) + 0x10)) = (f32) ((*((f32 *) (((s8 *) temp_s2) + 0x10))) + sp3C);
                *((f32 *) (((s8 *) temp_s2) + 0x14)) = (f32) ((*((f32 *) (((s8 *) temp_s2) + 0x14))) + sp40);
              }
            }
          }
        }
      }
    }
    else
    {
      *((f32 *) (((s8 *) temp_s1) + 0x80)) = *((f32 *) ((f32 *) 0x217FE0));
    }
  }
}


