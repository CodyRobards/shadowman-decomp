#include "decompdecomp_sync_bb8914b4f8c379155ec2.h"
#line 1 "func.c"
void func_8023EF3C(f32 *m, f32 *q)
{
  f32 m0;
  f32 m3;
  f32 m6;
  f32 m1;
  f32 m4;
  f32 m7;
  f32 m2;
  f32 m5;
  f32 m8;
  f32 d0, d1, d2;
  f32 l0;
  f32 l1;
  f32 l2;
  f32 c640;
  f32 c648;
  f32 c64c;
  f32 w;
  f32 x;
  f32 y;
  f32 z;
  f32 s;
  f32 p;
  f32 qq;
  f32 best;
  f32 t1;
  f32 t2;
  f32 t3;
  s32 i;
  f32 r0;
  f32 r1;
  f32 r2;
  m0 = m[0]; m3 = m[3]; m6 = m[6];
  m4 = m[4]; m1 = m[1]; m7 = m[7];
  m2 = m[2]; m5 = m[5]; m8 = m[8];
  l0 = ((m0 * m0) + (m3 * m3)) + (m6 * m6);
  c640 = *((f32 *) 0x202640);
  d0 = c640 - l0;
  l1 = ((m1 * m1) + (m4 * m4)) + (m7 * m7);
  d1 = c640 - l1;
  l2 = ((m2 * m2) + (m5 * m5)) + (m8 * m8);
  d2 = c640 - l2;
  w = (x = (y = (z = 0.0f)));
  if (*((f32 *) 0x202644) < (d0 * d0 + d1 * d1) + d2 * d2)
  {
    c648 = *((f32 *) 0x202648);
    if (c648 < l0)
    {
      do { r0 = sqrt((f64) l0); } while (0);
      d0 = c640 / r0;
      m0 *= d0; m3 *= d0; m6 *= d0;
    }
    if (c648 < l1)
    {
      do { do { r1 = sqrt((f64) l1); } while (0); } while (0);
      d1 = c640 / r1;
      m1 *= d1; m4 *= d1; m7 *= d1;
    }
    if (c648 < l2)
    {
      do { do { do { r2 = sqrt((f64) l2); } while (0); } while (0); } while (0);
      d2 = c640 / r2;
      m2 *= d2; m5 *= d2; m8 *= d2;
    }
  }
  c64c = *((f32 *) 0x20264C);
  p = m0 + c64c;
  qq = c64c - m0;
  best = (p + m4) + m8;
  t1 = (p - m4) - m8;
  t2 = (qq + m4) - m8;
  t3 = (qq - m4) + m8;
  i = 0;
  if (best < t1)
  {
    i = 1;
    best = t1;
  }
  if (best < t2)
  {
    i = 2;
    best = t2;
  }
  if (best < t3)
  {
    i = 3;
    best = t3;
  }
  if (best < (*((f32 *) 0x202650)))
  {
    q[0] = c64c;
    q[1] = 0.0f;
    q[2] = 0.0f;
    q[3] = 0.0f;
    return;
  }
  switch (i)
  {
    case 0:
      w = best;
      x = m7 - m5;
      y = m2 - m6;
      z = m3 - m1;
      break;

    case 1:
      w = m7 - m5;
      y = m3 + m1;
      x = best;
      z = m2 + m6;
      break;

    case 2:
      w = m2 - m6;
      x = m3 + m1;
      y = best;
      z = m7 + m5;
      break;

    case 3:
      w = m3 - m1;
      x = m2 + m6;
      z = best;
      y = m7 + m5;
      break;

  }

  s = (*((f32 *) 0x202654)) / __builtin_sqrtf(best);
  if (w < 0.0f)
  {
    s = -s;
  }
  q[0] = w * s;
  q[1] = x * s;
  q[2] = y * s;
  q[3] = z * s;
}

