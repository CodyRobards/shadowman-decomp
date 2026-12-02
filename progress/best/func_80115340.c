extern s8 D_8007E680[];
s32 func_80115494(void *, void *);
s32 func_801154E0(s32);
void func_80115340(s32 arg0, s32 arg1, u8 *arg2)
{
  u8 buf[0x28];
  s32 i;
  s32 n;
  u8 *dst;
  u8 *src;
  dst = D_8007E680;
  *((s32 *) (dst + 0x3C)) = 1; buf[1] = 0xFF; buf[0] = 0x23; buf[2] = 1; buf[3] = 3;
  *((s16 *) (&buf[4])) = (arg1 << 5) | (func_801154E0(arg1 & 0xFFFF) & 0xFF); buf[0x26] = 0xFF;
  for (i = 0; i < 0x20; i++)
  {
    buf[6 + i] = arg2[i];
  }

  if (arg0 != 0)
  {
    for (n = 0; n < arg0; n++)
    {
      *(dst++) = 0;
    }

  }
  src = buf;
  if (((s32) dst) & 3)
  {
    s32 *a = (s32 *) dst;
    u8 *b = src;
    __copy:
    {
      ((s32 *) a)[0] = ((s32 *) b)[0];
      ((s32 *) a)[1] = ((s32 *) b)[1];
      ((s32 *) a)[2] = ((s32 *) b)[2];
      ((s32 *) a)[3] = ((s32 *) b)[3]; a += 4; b += 0x10;
    }

    if (b != (buf + 0x20))
    {
      goto __copy;
    }
    func_80115494(a, buf);
    return;
  }
  dst[0x28] = 0xFE;
}

