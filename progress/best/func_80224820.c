extern void *D_8005EA2C;
extern void *D_800619D8;
s32 func_80224820(void *arg0, s32 arg1, s32 arg2)
{
  s32 i;
  s32 andf = 0xff;
  s32 orf = 0;
  s32 cl;
  f32 *m = (f32 *) (((u8 *) D_8005EA2C) + 0x3c);
  s16 *v = (s16 *) (((u8 *) (*((void **) (((u8 *) arg0) + 0x18)))) + ((arg1 & 0xffff) * 6));
  s32 *out = (s32 *) D_800619D8;
  s32 n = arg2 & 0xffff;
  f32 m0 = m[0];
  f32 m1 = m[1];
  f32 m2 = m[2];
  f32 m3 = m[3];
  f32 m6 = m[6];
  f32 m4 = m[4];
  f32 m5 = m[5];
  f32 m7 = m[7];
  f32 m8 = m[8];
  f32 m9 = m[9];
  f32 m10 = m[10];
  f32 m11 = m[11];
  f32 x;
  f32 y;
  f32 z;
  f32 o0;
  f32 o1;
  f32 o2;
  for (i = 0; i < n; i++)
  {
    x = (f32) v[0]; y = (f32) v[1]; z = (f32) v[2];
    o1 = (((x * m6) + (y * m7)) + (z * m8)) + m11;
    o2 = (((x * m3) + (y * m4)) + (z * m5)) + m10;
    do
    {
      {
        o0 = (((x * m0) + (y * m1)) + (z * m2)) + m9;
        cl = 0;
        if (o1 < o0)
        {
          cl = 1;
        }
        if (o0 < (-o1))
        {
          cl |= 2;
        }
        if (o1 < o2)
        {
          cl |= 8;
        }
        if (o2 < (-o1))
        {
          cl |= 4;
        }
        out[3] = cl; andf &= cl;
      }
      orf |= cl;
    }
    while (0);
    v += 3; out += 4;
  }

  if ((andf << 16) == 0)
  {
    if ((orf << 16) == 0) return 1;
    return 2;
  }
  return 0;
}
