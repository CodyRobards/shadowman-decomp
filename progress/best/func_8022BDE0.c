s32 func_80103480(s32, s32, u32);
extern s32 D_8005979C;
inline static int inline_fn(u8 *arg0, u8 arg1)
{
  return arg0[5] * arg1;
}

void func_8022BDE0(u8 *a)
{
  u32 i = 0;
  u32 count;
  s32 p;
  s32 ret;
  u32 off;
  u32 stride;
  count = inline_fn(a, a[4]);
  p = *((s32 *) (a + 0xc));
  stride = a[4] << 2;
  ret = func_80103480(D_8005979C, p, count << 2);
  do
  {
    off = (count - ret) << 2;
  }
  while (0);
  if (count != 0)
  {
    do
    {
      func_80103480(p + (i << 2), (D_8005979C + off) - (i << 2), stride);
      i += a[4];
    }
    while (i < count);
  }
}

