/**
 * Approximates sin(fraction*theta)/sin(theta) with a polynomial in sinSquared (= sin^2(theta)) and
 * fraction, whose coefficients are the ROM constants at 0x202680-0x20269C. At sinSquared=0 it returns
 * fraction. Quaternion slerp uses it for both blend weights and then normalises them.
 */
f32 compute_slerp_sin_weight(f32 sinSquared, f32 fraction)
{
  f32 fractionSq = fraction * fraction;
  f32 sinSquaredSq = sinSquared * sinSquared;
  f32 sum;
  f32 correction;
  f32 term;
  term = sinSquared * ((fraction - fraction * fractionSq) * *(f32 *)0x202680);
  correction = fraction * (*(f32 *)0x202688 - fractionSq * (fractionSq + *(f32 *)0x202684));
  correction *= *(f32 *)0x20268C;
  sum = fraction + term;
  term = sinSquaredSq * correction;
  sinSquaredSq *= sinSquared;
  fraction *= *(f32 *)0x202698 - fractionSq * (fractionSq * (*(f32 *)0x202690 - fractionSq) + *(f32 *)0x202694);
  fraction *= *(f32 *)0x20269C;
  sum += term;
  term = sinSquaredSq * fraction;
  return sum + term;
}


