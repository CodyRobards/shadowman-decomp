extern u8 D_80030630[];
extern u8 D_80074C48[];
s32 func_8025FEE8(char arg0)
{
  u8 *__repair_entry_temp;
  u8 *base;
  u8 *v1;
  u32 a0;
  u32 a3;
  u32 t0;
  u8 *temp;
  a0 = arg0;
  if (a0 == 0x19)
  {
    a0 = 7;
  }
  if (a0 == 0x14)
  {
    goto case14;
  }
  if (a0 < 0x15)
  {
    if (a0 == 1)
    {
      goto case1;
    }
    a3 = 0x1A;
    goto scan;
  }
  if (a0 == 0x17)
  {
    goto case17;
  }
  a3 = 0x1A;
  goto scan;
  case17:
  a3 = 0x1A;

  D_80074C48[1]++;
  goto scan;
  case14:
  D_80074C48[0]++;

  goto scan;
  case1:
  D_80074C48[2]++;

  a3 = 0x1A;
  scan:
  t0 = 0x1E;

  {
    do { base = D_80030630; } while (0);
    do { v1 = base; } while (0);
    do
    {
      loop_goto_1:
      if ((*((s16 *) v1)) != ((s16) a0))
      {
        __repair_entry_temp = temp;
        v1 += 0x20;
        temp = base + 0x3C0;
        do
        {
          if (v1 >= __repair_entry_temp)
          {
            return 0;
          }
        }
        while (0);
        goto loop_goto_1;
      }

    }
    while (0);
    if ((a0 == a3) && (v1[3] & 0x38))
    {
      do { v1 = base + 0x260; } while (0);
    }
  }
  if ((a0 == t0) && (v1[3] & 0x38))
  {
    do { v1 = base + 0x2E0; } while (0);
  }
  if ((v1[3] & 0x38) == 0)
  {
    v1[3] |= 8;
  }
  return 1;
}

