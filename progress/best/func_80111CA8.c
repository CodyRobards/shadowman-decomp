extern f64 D_00102280_d;
inline static f64 inline_fn()
{
  return *((f64 *) 0x1022B0);
}

s16 func_80111CA8(f64 arg0, f64 arg1, s32 arg4, s16 *arg5)
{
  u8 sp[0x48];
  s32 n;
  f64 q;
  f64 t;
  __repair_rows:
  {
    do
    {
      if (arg4 == 0)
      {
        if (arg0 <= arg1)
        {
          *arg5 = 0xFFFF;
          return 0x7FFF;
        }
        *arg5 = 0;
        return 0;
      }
      if (arg1 < (*((f64 *) 0x102280)))
      {
        arg1 = *((f64 *) 0x102280);
      }
      q = arg1 / arg0;
    }
    while (0);
  }

  if (arg0 <= (*((f64 *) 0x102288)))
  {
    arg0 = arg0;
    do
    {
      do
      {
        do
        {
          n = 0;
        }
        while (0);
      }
      while (0);
    }
    while (0);
    if (q != (*((f64 *) 0x102298)))
    {
      t = fabs(q);
      while ((*((f64 *) 0x1022A0)) <= t)
      {
        t *= *((f64 *) 0x1022A8);
        n++;
      }

      while (t < inline_fn())
      {
        t += t;
        n--;
      }

      if ((*((f64 *) 0x1022B8)) < q)
      {
        t = -t;
      }
    }
    *arg5 = (s16) ((s32) (q * (*((f64 *) 0x1022C0))));
  }
  if (0)
  {
    goto __repair_rows;
  }
  return (s16) ((s32) (t * t));
}

