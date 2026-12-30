s32 sprintf();
s32 append_string();
extern char gFloatWholeFormat[];
extern char gFloatFracFormat[];
extern s32 gFormatFloatSlot;
extern char gFormatFloatBuffers[][20];
inline static char *inline_fn(char (*arg0)[20], s32 arg1)
{
  return arg0[arg1];
}

/**
 * Format a float as decimal text into the next of ten rotating 20-char
 * buffers (gFormatFloatBuffers, indexed by gFormatFloatSlot wrapping at 10),
 * so callers such as draw_menu_text can keep several formatted numbers alive
 * at once. Prints the truncated integer part with "%d.", appends the scaled
 * fractional digits (none when fractional_digits is 0), then pads with '0'
 * after the '.' up to fractional_digits digits. Returns the buffer used.
 * The constant at 0x100538 is 10.0f, the per-digit scale factor.
 */
char *format_float(f32 value, s16 fractional_digits_in)
{
  s16 fractional_digits;
  char frac_buf[0x20];
  char *text;
  char *cursor;
  f32 scale;
  s32 count;
  s32 slot;
  slot = gFormatFloatSlot;
  text = gFormatFloatBuffers[slot];
  fractional_digits = fractional_digits_in;
  do
  {
    slot++;
    gFormatFloatSlot = slot; cursor = text;
    if ((slot = slot < 10) == 0)
    {
      gFormatFloatSlot = 0;
    }
    sprintf(text, gFloatWholeFormat, (s32) value);
    if (fractional_digits != 0)
    {
      scale = *((f32 *) 0x100538);
      for (count = 0; count < (fractional_digits - 1); count++)
      {
        scale *= *((f32 *) 0x100538);
      }

      sprintf(frac_buf, gFloatFracFormat, (s32) ((value * scale) - (((f32) ((s32) value)) * scale)));
      append_string(cursor, frac_buf);
      while ((*(cursor++)) != '.')
      {
      }

      count = 0;
      while ((*cursor) != 0)
      {
        cursor++;
        count++;
      }

      for (slot = fractional_digits; count < slot; count++)
      {
        *(cursor++) = '0';
      }

      *cursor = 0;
    }
    return text;
  }
  while (0);
}
