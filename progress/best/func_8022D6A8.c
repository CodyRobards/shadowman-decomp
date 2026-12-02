extern u8 D_800597B0[];
void func_8022D6A8(s16 *arg0, s32 arg1)
{
  int __repair_literal;
  s32 n;
  s32 i;
  s32 lo;
  s32 hi;
  s16 *p;
  s8 *ra;
  s8 *rb;
  f32 frac;
  u8 *base;
  lo = 0;
  hi = 0;
  base = D_800597B0;
  *((s16 *) (base + 0xA)) = 0;
  *((s16 *) (base + 0xC)) = 0;
  *((s16 *) (base + 0xE)) = 0;
  *((s16 *) (base + 0x10)) = 0;
  n = 0;
  if (arg0[0] != 0)
  {
    p = arg0;
    do
    {
      p += 5;
      n++;
    }
    while (p[0] != 0);
  }
  if (arg1 < arg0[0])
  {
    lo = 0;
    hi = 0;
  }
  if (arg1 >= arg0[(n - 1) * 5])
  {
    lo = n - 1;
    hi = lo;
  }
  __repair_literal = 0;
  if ((n - 1) > __repair_literal)
  {
    for (i = 0; i < (n - 1); i++)
    {
      s16 *r = arg0 + (i * 5);
      if ((arg1 >= r[0]) && (arg1 < r[5]))
      {
        lo = i;
        hi = i + 1;
      }
    }

  }
  if (hi == lo)
  {
    frac = 0.0f;
  }
  else
  {
    frac = ((f32) (arg1 - arg0[lo * 5])) / ((f32) (arg0[hi * 5] - arg0[lo * 5]));
  }
  ra = ((s8 *) arg0) + (lo * 10);
  ;
  *((s16 *) (base + 0xA)) = (s16) ((s32) (((f32) (((s8 *) arg0) + (lo * 10))[4]) + (frac * ((f32) ((((s8 *) arg0) + (hi * 10))[4] - (((s8 *) arg0) + (lo * 10))[4])))));
  *((s16 *) (base + 0xC)) = (s16) ((s32) (((f32) (((s8 *) arg0) + (lo * 10))[5]) + (frac * ((f32) ((((s8 *) arg0) + (hi * 10))[5] - (((s8 *) arg0) + (lo * 10))[5])))));
  *((s16 *) (base + 0xE)) = (s16) ((s32) (((f32) (((s8 *) arg0) + (lo * 10))[6]) + (frac * ((f32) ((((s8 *) arg0) + (hi * 10))[6] - (((s8 *) arg0) + (lo * 10))[6])))));
  *((s16 *) (base + 0x10)) = (s16) ((s32) (((f32) (((s8 *) arg0) + (lo * 10))[7]) + (frac * ((f32) ((((s8 *) arg0) + (hi * 10))[7] - (((s8 *) arg0) + (lo * 10))[7])))));
  *((s16 *) (base + 0x12)) = (s16) ((s32) (((f32) ((((s8 *) arg0) + (lo * 10))[8] + 8)) + (frac * ((f32) ((((s8 *) arg0) + (hi * 10))[8] - (((s8 *) arg0) + (lo * 10))[8])))));
  *((s16 *) (base + 0x14)) = (s16) ((s32) (((f32) ((((s8 *) arg0) + (lo * 10))[9] + 8)) + (frac * ((f32) ((((s8 *) arg0) + (hi * 10))[9] - (((s8 *) arg0) + (lo * 10))[9])))));
}

