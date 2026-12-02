f32 func_80113BE0(f32);
s32 func_80116EB0(void *, void *, s32);
extern s32 D_8002D1B4;
extern s32 D_8002D1C0;
extern s32 D_8005901C;
extern f32 D_80059738[20];
extern f32 D_80059780[];
s32 func_8022B388(void)
{
  f32 held_D_80059780;
  u16 *h = (volatile u16 *) D_80059738;
  f32 *f = (volatile f32 *) D_80059738;
  u8 *b = (volatile u8 *) D_80059738;
  short v = 1;
  f32 temp;
  if (b[0x2e])
  {
    h[0x30 / 2] = h[0x30 / 2] - 1;
    if (((s16) h[0x30 / 2]) <= 0)
    {
      b[0x2e] = 0; h[0x30 / 2] = (s16) (f[0x40 / 4] - (func_80113BE0(f[0x48 / 4]) * f[0x40 / 4]));
      func_80116EB0(&D_8005901C, &D_8002D1C0, 1);
      f[0x48 / 4] += f[0x44 / 4];
    }
  }
  else
  {
    h[0x30 / 2] = h[0x30 / 2] - 1;
    if (((s16) h[0x30 / 2]) <= 0)
    {
      b[0x2e] = 1; h[0x30 / 2] = (s16) (func_80113BE0(f[0x48 / 4]) * f[0x3c / 4]);
      func_80116EB0(&D_8005901C, &D_8002D1B4, 1);
      f[0x48 / 4] += f[0x44 / 4];
    }
  }
  temp = f[0x48 / 4];
  if ((*((f32 *) 0x201E5C)) <= temp)
  {
    if ((*((s32 *) (b + 0x34))) == 2)
    {
      f32 old = f[0x44 / 4];
      f[0x48 / 4] = (*((f32 *) 0x201E5C)) - old; f[0x44 / 4] = -old;
      if (!b[0x2e])
      {
        b[0x2e] = 1;
        func_80116EB0(&D_8005901C, &D_8002D1B4, 1);
        h[0x30 / 2] = (s16) (func_80113BE0(f[0x48 / 4]) * f[0x3c / 4]);
      }
      else
      {
        b[0x2e] = 0;
        func_80116EB0(&D_8005901C, &D_8002D1C0, 1);
        h[0x30 / 2] = (s16) (f[0x40 / 4] - (func_80113BE0(f[0x48 / 4]) * f[0x40 / 4]));
      }
    }
  }
  held_D_80059780 = D_80059780[0];
  if (!((!((*((f32 *) 0x201E60)) <= held_D_80059780)) && (!(held_D_80059780 <= 0.0f)))) {
      return v;
  }
    v = 0;
  return v;
}

