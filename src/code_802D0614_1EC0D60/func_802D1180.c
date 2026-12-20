#include "decompdecomp_sync_bb8914b4f8c379155ec2.h"
#line 1 "func.c"
extern u32 D_800458E0;
extern s32 D_8005E9FC;
s32 func_802364D0(s32);
s16 func_8023648C(s32);
s32 func_8023646C(s32);
f32 func_80236544(s32);
s32 func_80233D40(s32);
typedef struct 
{
  f32 f;
  s32 p;
} VE;
typedef struct E
{
  s16 type;
  s16 cnt;
  f32 a;
  f32 b;
  f32 c;
  f32 d;
  f32 e;
  f32 f;
  s32 g;
  f32 h;
  f32 i;
  f32 j;
  f32 pad2C;
  f32 pad30;
  VE *vp;
  f32 k;
  f32 l;
  s16 m;
  s16 n;
  u8 *str;
  f32 o;
  f32 p;
  s16 q;
  s16 r;
  s16 s;
  s16 pad56[3];
} E;
void func_802D1180(E *arg0, s32 arg1, s32 arg2, unsigned long arg3)
{
  u16 __repair_c_u16;
  u32 i;
  u32 k;
  u16 off;
  s32 n;
  s32 cnt;
  s32 cnt_b1;
  u8 c;
  f32 half;
  n = func_8023648C(D_8005E9FC);
  func_8023648C(D_8005E9FC);
  off = 0;
  func_802364D0(D_8005E9FC);
  i = 0;
  if (D_800458E0 != 0)
  {
    do
    {
      arg0[i].type = -1;
    } while (++i < D_800458E0);
  }

  i = 0;
  if (n != 0)
  {

    do
    {
    arg0[i].type = func_8023646C(D_8005E9FC) & 0xFF;
    arg0[i].s = func_8023646C(D_8005E9FC) & 0xFF;
    arg0[i].m = func_8023648C(D_8005E9FC);
    arg0[i].n = func_8023648C(D_8005E9FC);
    arg0[i].a = func_80236544(D_8005E9FC);
    arg0[i].b = func_80236544(D_8005E9FC);
    arg0[i].c = func_80236544(D_8005E9FC);
    arg0[i].h = arg0[i].a; arg0[i].i = arg0[i].b; arg0[i].j = arg0[i].c;
    arg0[i].d = func_8023648C(D_8005E9FC);
    arg0[i].e = func_80236544(D_8005E9FC);
    arg0[i].f = func_8023648C(D_8005E9FC) * (1.0f / 4096.0f);
    arg0[i].o = func_8023648C(D_8005E9FC) * (1.0f / 4096.0f);
    arg0[i].p = func_8023648C(D_8005E9FC) * (1.0f / 4096.0f);
    arg0[i].q = func_8023648C(D_8005E9FC);
    arg0[i].r = func_8023648C(D_8005E9FC);
    arg0[i].k = func_8023648C(D_8005E9FC) * (1.0f / 4096.0f);
    arg0[i].l = func_8023648C(D_8005E9FC) * (1.0f / 4096.0f);
    arg0[i].g = func_80233D40(D_8005E9FC);
    cnt = arg0[i].type;
    if (cnt < 6)
    {
      if (cnt >= 2)
      {
        cnt_b1 = func_8023648C(D_8005E9FC);
        arg0[i].cnt = cnt_b1;
        arg0[i].vp = (VE *) ((*(&arg2)) + off);
        off += cnt_b1 * 8;
        while (off & 3)
        {
          off++;
        }

        for (k = 0; k < ((u32) cnt_b1); k++)
        {
          arg0[i].vp[k].p = (*(&arg3)) + (func_8023648C(D_8005E9FC) << 3);
          arg0[i].vp[k].f = func_8023648C(D_8005E9FC) * (1.0f / 4096.0f);
        }

      }
    }
    if (arg0[i].type == 5)
    {
      c = func_8023646C(D_8005E9FC); __repair_c_u16 = c;
      arg0[i].str = (u8 *) ((*(&arg2)) + off);
      off += (__repair_c_u16) + 1;
      while (off & 3)
      {
        off++;
      }

      for (k = 0; k < ((u32) (__repair_c_u16)); k++)
      {
        arg0[i].str[k] = func_8023646C(D_8005E9FC);
      }

      arg0[i].str[__repair_c_u16] = 0;
    }
    } while (++i < (u32)n);
  }
}


