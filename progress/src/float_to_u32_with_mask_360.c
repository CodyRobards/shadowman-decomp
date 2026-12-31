extern u32 D_80075F50;
/**
 * Converts value to a u32 bit pattern via the split signed conversion (subtracting the 2^31 threshold
 * constant at 0x202A70 for large values), clears bits 0x360, stores the result to the shared
 * scratch/flag word D_80075F50, and returns it as a float with the 2^32 correction (double at
 * 0x202A78) for values that read as negative. One of a family of masked float-to-u32 helpers (cf.
 * float_to_u32_with_mask_3C0).
 */
f32 float_to_u32_with_mask_360(f32 value)
{
  f32 threshold = *((f32 *) 0x202A70);
  s32 converted;
  f64 convertedDouble;
  if (!(threshold <= value))
  {
    converted = (s32) value;
  }
  else
  {
    converted = ((s32) (value - threshold)) | ((s32) 0x80000000);
  }
  converted &= ~0x360;
  D_80075F50 = (u32) converted;
  convertedDouble = (f64) converted;
  if (converted < 0)
  {
    convertedDouble += *((f64 *) 0x202A78);
  }
  return (f32) convertedDouble;
}
