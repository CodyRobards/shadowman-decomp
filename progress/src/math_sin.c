extern f64 gSinPolyCoeffs[];
extern f32 gSinOutOfRangeResult;
/**
 * SN64 library sine. Tiny positive inputs are returned unchanged and other
 * small positive inputs use a polynomial in angle^2. Larger handled inputs
 * are reduced by the nearest multiple of pi (negating the polynomial result
 * for odd multiples); inputs outside the handled exponent range return
 * gSinOutOfRangeResult.
 */
f32 math_sin(f32 angle)
{
  f32 value, valueSq, scratch, result, poly;
  f64 *coeffs;
  s32 signExpOrQuadrant;
  signExpOrQuadrant = *(s32 *)&angle >> 22;
  signExpOrQuadrant &= 0x1FF;
  value = angle;
  if (signExpOrQuadrant < 0xFF) {
    if (signExpOrQuadrant >= 0xE6) {
      valueSq = value * value;
      coeffs = gSinPolyCoeffs;
      poly = ((((coeffs[4] * valueSq) + coeffs[3]) * valueSq + coeffs[2]) * valueSq + coeffs[1]);
      return value + (value * valueSq) * poly;
    }
    return value;
  }
  if (signExpOrQuadrant < 0x136) {
    scratch = value * 0.31830988618379067;
    signExpOrQuadrant = (scratch >= 0.0f) ? scratch + 0.5f : scratch - 0.5f;
    scratch = signExpOrQuadrant;
    value = value - scratch * 3.1415926218032837;
    value = value - scratch * 3.178650954705639e-08;
    valueSq = value * value;
    coeffs = gSinPolyCoeffs;
    scratch = value * valueSq;
    poly = ((((coeffs[4] * valueSq) + coeffs[3]) * valueSq + coeffs[2]) * valueSq + coeffs[1]);
    scratch = scratch * poly;
    result = value + scratch;
    if (signExpOrQuadrant & 1) return -result;
    return result;
  }
  return gSinOutOfRangeResult;
}
