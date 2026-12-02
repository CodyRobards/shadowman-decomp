f64 func_8011C350(f64, f64);
extern char D_8002BF81[];
extern f64 D_00102AD8;
extern f64 D_00102AE0;
extern f64 D_00102AE8;
extern f64 D_00102AF0;
extern f64 D_00102AF8;
extern f64 D_00102B00;
extern f64 D_00102B10;
extern f64 D_00102B18;
extern f64 D_00102B20;
extern f64 D_00102B28;
extern f64 D_00102B30;
extern f64 D_00102B38;
extern f64 D_00102AD0;
inline static double inline_fn(f64 arg0)
{
  return arg0 * (*((f64 *) 0x102B28));
}

f64 func_8011C0B0(u8 *arg0, u8 **arg1)
{
  u8 *s;
  u8 **end;
  u8 ch;
  u8 *table;
  f64 sign;
  f64 scale;
  f64 value;
  f64 ten;
  f64 threshold;
  f64 part;
  f64 exponent;
  f64 esign;
  f64 digit;
  table = (u8 *) D_8002BF81; s = arg0; end = arg1; sign = *((f64 *) 0x102AD8); scale = *((f64 *) 0x102AE0);
  while ((*((u8 *) (((u8 *) D_8002BF81) + (*((u8 *) s))))) & 0x20)
  {
    ++s;
  }

  ch = *s;
  if (!ch)
  {
    return *((f64 *) 0x102AE8);
  }
  if (ch == '+')
  {
    ++s;
  }
  if ((*s) == '-')
  {
    ++s;
    sign = *((f64 *) 0x102AF0);
  }
  ch = *s; value = *((f64 *) 0x102AF8);
  if (ch)
  {
    ten = *((f64 *) 0x102B00); threshold = *((f64 *) 0x102AD0);
    do
    {
      if (ch == '.')
      {
        if (scale == value)
        {
          scale = *((f64 *) 0x102B10);
          ++s;
          ch = *s;
          continue;
        }
        break;
      }
      ch = *s;
      if (((u8 *) D_8002BF81)[ch] & 2)
      {
        if (scale != value)
        {
          part = ((f64) (ch - '0')) / scale;
        }
        else
        {
          part = (f64) (ch - '0');
        }
        ++s;
        if (((threshold - part) * ten) < value)
        {
          return threshold;
        }
        if (scale != value)
        {
          scale *= ten; value += part;
        }
        else
        {
          value = value * ten;
          value = value + part;
        }
        ch = *s;
      }
      else
      {
        break;
      }
    }
    while (ch);
  }
  value *= sign;
  if (((*s) == 'E') || ((*s) == 'e'))
  {
    ++s;
    exponent = *((f64 *) 0x102B18); ch = *s; esign = exponent;
    if (ch == '+')
    {
      ++s;
      ch = *s;
    }
    if (ch == '-')
    {
      ++s;
      esign = *((f64 *) 0x102B20);
    }
    while ((*s) && (((u8 *) D_8002BF81)[*s] & 2))
    {
      ch = *(s++); exponent = inline_fn(exponent) + ((f64) (ch - '0'));
    }

    sign = func_8011C350(*((f64 *) 0x102B30), exponent);
    if (esign != (*((f64 *) 0x102B38)))
    {
      value /= sign;
    }
    else
    {
      value *= sign;
    }
  }
  if (end)
  {
    *end = s;
  }
  return value;
}

