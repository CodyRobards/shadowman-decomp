f64 pow_double_value(f64, f64);
extern u8 gCharacterClasses[];
extern const f64 D_00102AD0, D_00102AF8, D_00102B00, D_00102B08, D_00102B10, D_00102B28;

/**
 * Parses a decimal floating-point number (strtod-style) from the
 * NUL-terminated string `text`: skips leading whitespace (ctype flag
 * 0x20 in gCharacterClasses), reads an optional sign, integer and fraction
 * digits (flag 0x02), and an optional 'E'/'e' exponent applied with
 * pow_double_value(10, exponent). The factor starts at the 1.0 sentinel
 * (integer part) and becomes 0.1 after '.'; fraction digits are
 * divided by it while integer digits multiply the result by 10.
 * Returns the signed value (DBL_MAX, D_00102AD0, on overflow; 0.0 for
 * an empty string) and, when endPtr is non-NULL, stores the first
 * unparsed character in *endPtr. Used by sscanf for %f/%e/%g.
 */
f64 parse_decimal_double(u8 *text, u8 **endPtr)
{
  u8 currentChar;
  f64 signFactor;
  f64 factor;
  f64 parsedValue;
  f64 digitPart;

  signFactor = *(f64 *) 0x102AD8;
  factor = *(f64 *) 0x102AE0;
  while (gCharacterClasses[*text] & 0x20)
  {
    text++;
  }
  if (!*text)
  {
    return *(f64 *) 0x102AE8;
  }
  if (*text == '+')
  {
    text++;
  }
  if (*text == '-')
  {
    text++;
    signFactor = *(f64 *) 0x102AF0;
  }
  parsedValue = D_00102AF8;
  while ((currentChar = *text) != 0)
  {
    if (currentChar == '.')
    {
      if (factor == D_00102AF8)
      {
        factor = D_00102B10;
        text++;
        continue;
      }
      break;
    }
    if (!(gCharacterClasses[*text] & 2))
    {
      break;
    }
    if (factor != D_00102AF8)
    {
      digitPart = (f64) (*text - '0') / factor;
    }
    else
    {
      digitPart = (f64) (*text - '0');
    }
    text++;
    if ((D_00102AD0 - digitPart) * D_00102B00 < parsedValue)
    {
      return D_00102AD0;
    }
    if (factor != D_00102AF8)
    {
      factor *= D_00102B08;
      parsedValue += digitPart;
    }
    else
    {
      parsedValue *= D_00102B08;
      parsedValue += digitPart;
    }
  }
  parsedValue *= signFactor;
  if (*text == 'E' || *text == 'e')
  {
    text++;
    factor = *(f64 *) 0x102B18;
    currentChar = *text;
    signFactor = factor;
    if (currentChar == '+')
    {
      text++;
      currentChar = *text;
    }
    if (currentChar == '-')
    {
      text++;
      signFactor = *(f64 *) 0x102B20;
    }
    while (*text && (gCharacterClasses[*text] & 2))
    {
      factor *= D_00102B28;
      factor += (f64) (*text++ - '0');
    }
    factor = pow_double_value(*(f64 *) 0x102B30, factor);
    if (signFactor != *(f64 *) 0x102B38)
    {
      parsedValue /= factor;
    }
    else
    {
      parsedValue *= factor;
    }
  }
  if (endPtr)
  {
    *endPtr = text;
  }
  return parsedValue;
}
