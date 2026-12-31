/**
 * Inverse of convert_float_matrix_to_fixed: unpacks a fixed-point matrix (as stored by that packing:
 * high halves in the first eight words, low halves in the next eight) into the float matrix mf[4][4].
 * Each pair of 16-bit halves is recombined into a signed fixed value and multiplied by the scale
 * constant at 0x00102460. No direct callers are known; called through a pointer/table.
 */
void convert_fixed_matrix_to_float(f32 *mf, s32 *m)
{
  s32 *srcHi;
  s32 *srcLo;
  f32 *row;
  f32 *dst;
  s32 i;
  s32 j;
  u32 hi;
  u32 lo;
  u32 mask;
  f32 scale;
  srcHi = m;
  srcLo = m + 8;
  i = 0;
  mask = 0xFFFF0000;
  scale = *((f32 *) 0x102460);
  row = mf;
  do
  {
    j = 0;
    dst = row;
 do { do { u32 x, y; hi = *((u32 *) srcHi); lo = *((u32 *) srcLo); srcLo += 1; srcHi += 1; x = (hi & mask) | (lo >> 16); y = ((hi << 16) & mask) | (lo & 0xFFFF); dst[0] = ((f32) ((s32) x)) * scale; dst[1] = ((f32) ((s32) y)) * scale; dst += 2; j += 1; } while (j < 2); } while (0);
    i += 1;
    row += 4;
  }
  while (i < 4);
}

