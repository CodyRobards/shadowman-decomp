extern u8 gCharacterClasses[];
extern u8 D_8002C0C0[];
u8 *str_chr(u8 *, s32);

/* Unsigned string-to-integer parser (the libc strtoul used by the
 * sscanf implementation for %u/%x): skips leading whitespace
 * (character-class bit 0x20), accepts an optional '+', rejects '-'
 * outright (returns 0, unlike parse_s32 where it negates), and picks
 * base 16/8/10 from a 0x prefix when base is 0. Digits are lowercased
 * and looked up in the D_8002C0C0 alphabet; on overflow it returns -1
 * (0xFFFFFFFF). If endOut is non-NULL it stores the first unconverted
 * character there. */
u32 parse_u32(u8 *text, u8 **endOut, s32 base)
{
  u32 value;
  u8 digitChar;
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
    return 0;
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
    if (!(gCharacterClasses[*text] & 0xE))
    {
      break;
    }
    digitChar = *(text++);
    if ((digitChar >= 'A') && (digitChar <= 'Z'))
    {
      digitChar += 0x20;
    }
    digitPos = str_chr(D_8002C0C0, digitChar);
    if (digitPos == NULL)
    {
      text--;
      break;
    }
    digitChar = digitPos - D_8002C0C0;
    if (digitChar >= base)
    {
      text--;
      break;
    }
    if ((((u32) (~digitChar)) / base) < value)
    {
      return -1;
    }
    value = (base * value); value += digitChar;
  }

  if (endOut != NULL)
  {
    *endOut = text;
  }
  return value;
}
