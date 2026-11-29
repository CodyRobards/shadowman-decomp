s32 func_80268E6C(s32, s32);
extern s32 D_8002DBD0[];
extern char D_8007DB78[];
s32 func_802A7C3C(void)
{
  char s0 = 0;
  char *base;
  s32 temp;
  if (D_8002DBD0[1] != 0xA)
  {
    do { temp = D_8002DBD0[5]; } while (0);
    if (temp != 0xA)
    {
      return 0;
    }
    s0 = 1;
  }
  base = D_8007DB78;
  if ((*((u8 *) ((base + s0) + 0x48))) == 1)
  {
    if (func_80268E6C(5, -0x64) != 0)
    {
      *((f32 *) ((base + (s0 * 0x10)) + 0x78)) = *((f32 *) 0x216308);
      return 1;
    }
  }
  return 0;
}

