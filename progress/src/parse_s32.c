u8 *str_chr(u8 *, s32);
extern u8 gCharacterClasses[];
extern u8 gDigitAlphabet[];

/* Signed string-to-integer parser (the libc strtol used by the sscanf
 * implementation for %d/%i): skips leading whitespace (character-class
 * bit 0x20), accepts an optional sign, picks base 16/8/10 from a 0x prefix
 * when base is 0, then accumulates digits found in gDigitAlphabet. On
 * overflow it returns INT_MAX/INT_MIN by sign; if endOut is non-NULL it
 * stores the first unconverted character there. */
s32 parse_s32(u8 *text, u8 **endOut, s32 base)
{
  s32 sign = 1;
  s32 value;
  s32 ch;
  char lowerDigit;
  u8 *digitPos;
  while (gCharacterClasses[*text] & 0x20)
  {
    text++;
  }

  if ((*text) == 0)
  {
    return 0;
  }
  if ((*text) == '+')
  {
    text++;
  }
  if ((*text) == '-')
  {
    text++;
    sign = -1;
  }
  value = 0;
  if (base == 0)
  {
    if ((*text) == '0')
    {
      text++;
      if (((*text) == 'x') || ((*text) == 'X'))
      {
        base = 16;
        text++;
      }
      else
      {
        base = 8;
      }
    }
    else
    {
      base = 10;
    }
  }
  while ((*text) != 0)
  {
    ch = *text;
    if (!(gCharacterClasses[ch] & 0xE))
    {
      break;
    }
    lowerDigit = ch;
    text++;
    if (((u32) (ch - 'A')) < 26)
    {
      lowerDigit = ch + 0x20;
    }
    digitPos = str_chr(gDigitAlphabet, lowerDigit & 0xFF);
    if (digitPos == 0)
    {
      text--;
      break;
    }
    lowerDigit = (u8) (digitPos - gDigitAlphabet);
    if (lowerDigit >= base)
    {
      text--;
      break;
    }
    if (((0x7FFFFFFF - lowerDigit) / base) < value)
    {
      if (sign == 1)
      {
        return 0x7FFFFFFF;
      }
      return 0x80000000;
    }
    value = value * base; value += lowerDigit;
  }

  value *= sign;
  if (endOut != 0)
  {
    *endOut = text;
  }
  return value;
}
