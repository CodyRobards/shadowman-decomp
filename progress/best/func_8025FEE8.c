extern u8 D_80030630[];
extern u8 D_80074C48[];
inline static s16 inline_fn(u32 arg0)
{
  return (s16) arg0;
}

s32 func_8025FEE8(u32 arg0)
{
  u8 *__base_D_80030630;
  u8 *v1;
  u32 a0 = arg0;
  u32 a3;
  u32 t0;
  if (a0 == 0x19)
  {
    a0 = 7;
  }
  if (a0 == 0x14)
  {
    D_80074C48[0]++;
  }
  else
    if (a0 < 0x15)
  {
    if (a0 == 1)
    {
      D_80074C48[2]++;
    }
    else
    {
      do
      {
        a3 = 0x1A;
      }
      while (0);
      goto scan;
    }
  }
  else
    if (a0 == 0x17)
  {
    D_80074C48[1]++;
  }
  a3 = 0x1A;
  scan:
  t0 = 0x1E;

  do
  {
    __base_D_80030630 = D_80030630;
  }
  while (0);
  v1 = __base_D_80030630;
  while ((*((s16 *) v1)) != inline_fn(a0))
  {
    v1 += 0x20;
    do
    {
      if (v1 >= (__base_D_80030630 + 0x3C0))
      {
        return 0;
      }
    }
    while (0);
  }

  if ((a0 == a3) && (v1[3] & 0x38))
  {
    v1 = (u8 *) (((s32) __base_D_80030630) + 0x260);
  }
  if ((a0 == t0) && (v1[3] & 0x38))
  {
    v1 = __base_D_80030630 + 0x2E0;
  }
  if (!(v1[3] & 0x38))
  {
    v1[3] |= 8;
  }
  return 1;
}

