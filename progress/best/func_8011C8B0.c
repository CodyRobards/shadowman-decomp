extern u8 D_8002BF81[];
extern u8 D_8002C0C0[];
s32 func_80118778(u8 *, s32);
u32 func_8011C8B0(u8 *arg0, u8 **arg1, s32 arg2)
{
  u32 val;
  u32 __repair_val_1;
  u8 d;
  {
    while (D_8002BF81[*arg0] & 0x20)
    {
      arg0++;
    }

    val = 0;
    if ((*arg0) == 0)
    {
      return val;
    }
    if ((*arg0) == '+')
    {
      arg0++;
    }
    if ((*arg0) == '-')
    {
      return 0;
    }
    __repair_val_1 = 0;
  }
  if (arg2 == 0)
  {
    if (!((*arg0) != '0'))
    {
      arg0++;
      if (((*arg0) == 'x') || ((*arg0) == 'X'))
      {
        arg2 = 16;
        arg0++;
      }
      else
      {
        arg2 = 8;
      }
    }
    else
    {
      arg2 = 10;
    }
  }
  while (((*arg0) != 0) && (D_8002BF81[*arg0] & 0xE))
  {
    d = *arg0;
    if ((d >= 'A') && (d <= 'Z'))
    {
      d += 0x20;
    }
    d = func_80118778(D_8002C0C0, d);
    arg0++;
    if (d == 0)
    {
      arg0--;
      break;
    }
    {
      d -= (s32) D_8002C0C0;
    }
    if (((u32) d) >= ((u32) arg2))
    {
      {
        arg0--;
      }
      break;
    }
    __repair_val_1 = __repair_val_1 * arg2; __repair_val_1 += d;
  }

  if (arg1 != NULL)
  {
    *arg1 = arg0;
  }
  return __repair_val_1;
}

