extern unsigned char D_80075F68[];
s32 func_8026E230(s32 arg0_in)
{
  s32 arg0;
  s32 idx = arg0;
  s32 t;
  s32 m;
  arg0 = arg0_in;
  t = arg0;
  if (arg0 < 0)
  {
    t = arg0 + 7;
    if (1)
    {
    }
  }
  idx = t >> 3;
  t = (arg0 - (idx * 8)); m = 1 << t;
  arg0_in = m;
 do { return D_80075F68[idx & 0xFF] & m; } while (0);
}
