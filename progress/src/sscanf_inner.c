#define READ_INPUT() { ch = *input++; if (ch != 0) charsRead++; else ch = 0; }
#define READ_T() ch = *input++; do { ch = ch ? (charsRead++, ch) : 0; } while (0)
#define NEXT_ARG(type) ((type *)(++*args)[-1])
s32 digit_char_or_zero(s32);
s32 text_delimiter_code(s32);
s32 uppercase_ascii_down_by_0x20(s32);
s32 hex_digit_or_zero(s32);
u32 is_ascii_byte(u32);
u8 *str_chr(u8 *, s32);
s32 parse_s32(u8 *, u8 **, s32);
u32 parse_u32(u8 *, u8 **, s32);
f64 parse_decimal_double(u8 *, u8 **);
/**
 * Core of the game's sscanf: walks the format string, skipping/storing input per conversion
 * (%d/%i/%u/%x/%o/%p, %f/%e/%g, %c, %s, %[...] scansets, %n), honouring width, suppression '*', and
 * h/l/L length modifiers, and stores into the varargs pointers. Returns the number of items assigned.
 * Wrapped by sscanf.
 */
s32 sscanf_inner(u8 *input, u8 *format0, void ***args)
{
  u8 *format;
  u8 buffer[200];
  u8 *end;
  s32 assign;
  u8 isLong;
  u8 isLongLong;
  s32 isSigned;
  s32 signedValue;
  u32 unsignedValue;
  u8 *out;
  u8 conversion;
  s32 ch;
  s32 width;
  s32 charsRead;
  u8 isShort;
  u8 isShort_1;
  s32 assigned;
  s32 base;
  s32 remaining;
  u8 seenPoint;
  f64 realValue;
  u8 invert;
  format = format0;
  charsRead = (assigned = 0);
  READ_T();
  while (*format)
  {
    if (!is_ascii_byte(*format))
    {
      remaining = str_len(format);
      if (remaining > 0)
      {
        while ((remaining--) > 0)
        {
          if ((!ch) || (ch != (*(format++))))
          {
            return assigned;
          }
          READ_INPUT();
        }

        continue;
      }
    }
    conversion = *(format++);
    if (conversion != '%')
    {
      if (!ch)
      {
        break;
      }
      if (text_delimiter_code(conversion))
      {
        while (text_delimiter_code(ch))
        {
          READ_T();
        }

      }
      else
      {
        if (ch != conversion)
        {
          break;
        }
        READ_INPUT();
      }
      continue;
    }
    if ((*format) == '*')
    {
      assign = 0;
      ++format;
    }
    else
    {
      assign = 1;
    }
    width = 0;
    while (digit_char_or_zero(*format))
    {
      width *= 10;
      width += (*(format++)) - '0';
    }

    if (width == 0)
    {
      width = -1;
    }
    isShort = 0;
    isLongLong = 0;
    isLong = 0;
    while ((((((*format) == 'h') || ((*format) == 'l')) || ((*format) == 'L')) || ((*format) == 'a')) || ((*format) == 'q'))
    {
      switch (*(format++))
      {
        case 'h':
          isShort = 1;
          break;

        case 'l':
          if (!isLong)
        {
          isLong = 1;
          break;
        }

        case 'L':

        case 'q':
          isLongLong = 1;
          break;

        case 'a':
          return assigned;

      }

    }

    if (!(*format))
    {
      break;
    }
    end = buffer;
    conversion = *(format++);
    if (((conversion != '[') && (conversion != 'c')) && (conversion != 'n'))
    {
      while (text_delimiter_code(ch))
      {
        READ_INPUT();
      }

    }
    switch (conversion)
    {
      case '%':
        if (ch != conversion)
      {
        return assigned;
      }
        break;

      case 'n':
        if (assign)
      {
        *((s32 *) (++(*args))[-1]) = charsRead;
      }
        break;

      case 'c':
        if (assign)
      {
        if (!(out = (u8 *) (++(*args))[-1]))
        {
          return assigned;
        }
      }
        if (!ch)
      {
        return assigned;
      }
        if (width == (-1))
      {
        width = 1;
      }
        if (assign)
      {
        do
        {
          *(out++) = ch;
          ch = *(input++);
          if (ch)
          {
            ++charsRead;
          }
          else break;
        }
        while ((--width) > 0);
      }
      else
      {
        do
        {
          ch = *(input++);
          if (ch) ++charsRead; else break;
          if (width <= 0)
          {
            break;
          }
          --width;
        }
        while (1);
      }
        if (assign)
      {
        ++assigned;
      }
        break;

      case 's':
        if (assign)
      {
        if (!(out = (u8 *) (++(*args))[-1]))
        {
          return assigned;
        }
      }
        if (!ch)
      {
        return assigned;
      }
        while (!text_delimiter_code(ch))
      {
        if (assign)
        {
          *(out++) = ch;
        }
        ch = *(input++);
        if (!ch)
        {
          break;
        }
        ++charsRead;
        if ((width > 0) && ((--width) <= 0))
        {
          break;
        }
      }

        if (assign)
      {
        *out = 0;
        ++assigned;
      }
        break;

      case 'X':

      case 'x':
        base = 16;
        isSigned = 0;
        goto integer;

      case 'o':
        base = 8;
        isSigned = 0;
        goto integer;

      case 'u':
        base = 10;
        isSigned = 0;
        goto integer;

      case 'd':
        base = 10;
        isSigned = 1;
        goto integer;

      case 'i':
        base = 0;
        isSigned = 1;
        goto integer;
        integer:
      if (!ch)
      {
        return assigned;
      }

        if ((ch == '-') || (ch == '+'))
      {
        *(end++) = ch;
        if (width > 0)
        {
          --width;
        }
        ch = *(input++);
        if (ch)
        {
          ++charsRead;
        }
      }
        if (ch == '0')
      {
        if (width > 0)
        {
          --width;
        }
        *(end++) = ch;
        ch = *(input++);
        if (ch)
        {
          ++charsRead;
        }
        if (uppercase_ascii_down_by_0x20(ch) == 'x')
        {
          if (base == 0)
          {
            base = 16;
          }
          if (base == 16)
          {
            if (width > 0)
            {
              --width;
            }
            ch = *(input++);
            if (ch)
            {
              ++charsRead;
            }
          }
        }
        else
          if (base == 0)
        {
          base = 8;
        }
      }
        if (base == 0)
      {
        base = 10;
      }
        do
      {
        if (base == 16)
        {
          if (!hex_digit_or_zero(ch))
          {
            break;
          }
        }
        else
          if ((!digit_char_or_zero(ch)) || ((ch - '0') >= base))
        {
          break;
        }
        *(end++) = ch;
        if (width > 0)
        {
          --width;
        }
        ch = *(input++);
        if (!ch)
        {
          break;
        }
        ++charsRead;
      }
      while (width != 0);
        if ((end == buffer) || ((buffer == (end - 1)) && ((buffer[0] == '+') || (buffer[0] == '-'))))
      {
        return assigned;
      }
        *end = 0;
        if (isSigned)
      {
        signedValue = parse_s32(buffer, &end, base);
      }
      else
      {
        unsignedValue = parse_u32(buffer, &end, base);
      }
        if (end == buffer)
      {
        return assigned;
      }
        if (assign)
      {
        if (!isSigned)
        {
          if (isLongLong)
          {
            *((u32 *) (++(*args))[-1]) = unsignedValue;
          }
          else
            if (isLong)
          {
            *((unsigned long *) (++(*args))[-1]) = unsignedValue;
          }
          else
            if ((u8) isShort)
          {
            *((u16 *) (++(*args))[-1]) = unsignedValue;
          }
          else
          {
            *((u32 *) (++(*args))[-1]) = unsignedValue;
          }
        }
        else
          if (((!isLongLong) && (!isLong)) && ((u8) isShort))
        {
          *((s16 *) (++(*args))[-1]) = signedValue;
        }
        else
        {
          *((s32 *) (++(*args))[-1]) = signedValue;
        }
        ++assigned;
      }
        break;

      case 'E':

      case 'G':

      case 'e':

      case 'f':

      case 'g':
        if (!ch)
      {
        return assigned;
      }
        if ((ch == '-') || (ch == '+'))
      {
        *(end++) = ch;
        ch = *(input++);
        if (!ch)
        {
          return assigned;
        }
        ++charsRead;
        if (width > 0)
        {
          --width;
        }
      }
      {
        u8 point = '.';
        isShort_1 = 0;
        seenPoint = 0;
        do
      {
        if (digit_char_or_zero(ch))
        {
          *(end++) = ch;
        }
        else
          if ((((u8) isShort_1) && (end[-1] == 'e')) && ((ch == '-') || (ch == '+')))
        {
          *(end++) = ch;
        }
        else
          if ((!((u8) isShort_1)) && (uppercase_ascii_down_by_0x20(ch) == 'e'))
        {
          isShort_1 = (seenPoint = 1);
          *(end++) = 'e';
        }
        else
          if ((ch == point) && (!seenPoint))
        {
          seenPoint = 1;
          *(end++) = ch;
        }
        else
        {
          break;
        }
        if (width > 0)
        {
          --width;
        }
        ch = *(input++);
        if (!ch)
        {
          break;
        }
        ++charsRead;
      }
      while (width != 0);
      }
        if ((((end == buffer) || (end[-1] == '-')) || (end[-1] == '+')) || (end[-1] == 'e'))
      {
        return assigned;
      }
        *end = 0;
        realValue = parse_decimal_double(buffer, &end);
        if (end == buffer)
      {
        return assigned;
      }
        if (assign)
      {
        if (isLongLong || isLong)
        {
          *((f64 *) (++(*args))[-1]) = realValue;
        }
        else
        {
          *((f32 *) (++(*args))[-1]) = realValue;
        }
        ++assigned;
      }
        break;

      case '[':
        if (assign)
      {
        if (!(out = (u8 *) (++(*args))[-1]))
        {
          return assigned;
        }
      }
        if (!ch)
      {
        return assigned;
      }
        invert = 0;
        if ((*format) == '^')
      {
        ++format;
        invert = 1;
      }
        {
        u8 close = ']';
        while (((conversion = *(format++)) != 0) && (conversion != close))
      {
        if (((((conversion == '-') && (*format)) && ((*format) != close)) && (end > buffer)) && ((*format) >= end[-1]))
        {
          for (conversion = end[-1] + 1; conversion < (*format); ++conversion)
          {
            *(end++) = conversion;
          }

        }
        else
        {
          *(end++) = conversion;
        }
      }

        }
        if (!conversion)
      {
        return assigned;
      }
        unsignedValue = charsRead;
        *end = 0;
        do
      {
        if ((str_chr(buffer, (u8) ch) == 0) != invert)
        {
          break;
        }
        if (assign)
        {
          *(out++) = ch;
        }
        if (width > 0)
        {
          --width;
        }
        ch = *(input++);
        if (!ch)
        {
          break;
        }
        ++charsRead;
      }
      while (width != 0);
        if (charsRead == unsignedValue)
      {
        return assigned;
      }
        if (assign)
      {
        *out = 0;
        ++assigned;
      }
        break;

      case 'p':
        base = 16;
        isLong = 1;
        goto integer;

      default:
        break;

    }

  }

  done:
  return assigned;

}

