s32 sprintf();
s32 func_8011BF20();
extern char gFloatWholeFormat[];
extern char gFloatFracFormat[];
extern s32 gFormatFloatSlot;
extern char gFormatFloatBuffers[][20];
inline static char *inline_fn(char (*arg0)[20], s32 arg1)
{
  return arg0[arg1];
}

char *format_float(f32 value, s16 digits_in)
{
  s16 digits;
  char buf[0x20];
  char *str;
  char *p;
  f32 scale;
  s32 i;
  s32 n;
  n = gFormatFloatSlot;
  str = gFormatFloatBuffers[n];
  digits = digits_in;
  do
  {
    n++;
    gFormatFloatSlot = n; p = str;
    if ((n = n < 10) == 0)
    {
      gFormatFloatSlot = 0;
    }
    sprintf(str, gFloatWholeFormat, (s32) value);
    if (digits != 0)
    {
      scale = *((f32 *) 0x100538);
      for (i = 0; i < (digits - 1); i++)
      {
        scale *= *((f32 *) 0x100538);
      }

      sprintf(buf, gFloatFracFormat, (s32) ((value * scale) - (((f32) ((s32) value)) * scale)));
      func_8011BF20(p, buf);
      while ((*(p++)) != '.')
      {
      }

      i = 0;
      while ((*p) != 0)
      {
        p++;
        i++;
      }

      for (n = digits; i < n; i++)
      {
        *(p++) = '0';
      }

      *p = 0;
    }
    return str;
  }
  while (0);
}


