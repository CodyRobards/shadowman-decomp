extern unsigned char D_80059848;
extern short D_80059850;
extern signed char D_8005984D;
inline static int inline_fn(volatile unsigned int arg0)
{
  return arg0 < 7U;
}

void func_8022DEB0(void)
{
  register volatile unsigned int temp;
  if (D_80059848 == 2)
  {
    D_80059850 = 0;
    D_8005984D = 0;
    return;
  }
  temp = (u8) D_80059848;
  if (inline_fn(temp))
  {
  }
}

