extern u32 D_80075F50;
/**
 * Converts value to an integer (subtracting the 0x202A80 threshold and setting the sign bit when value
 * >= threshold, the split needed for the float-to-u32 range), clears mask 0x2E0, and stores the result
 * as u32 in D_80075F50. Returns that integer converted back to float, adding the 0x202A88 double
 * correction when it is negative (the unsigned 2^32 fixup).
 */
f32 float_to_u32_with_mask_2E0(f32 value)
{
  f32 threshold = *((f32 *) 0x202A80);
  s32 intValue;
  f64 doubleValue;
  if (!(threshold <= value))
  {
    intValue = (s32) value;
  }
  else
  {
    intValue = ((s32) (value - threshold)) | ((s32) 0x80000000);
  }
  intValue &= ~0x2E0;
  D_80075F50 = (u32) intValue;
  doubleValue = (f64) intValue;
  if (intValue < 0)
  {
    doubleValue += *((f64 *) 0x202A88);
  }
  return (f32) doubleValue;
}


