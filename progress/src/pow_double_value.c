f64 exp_double_value(f64);
f64 log_double_value(f64);
/**
 * Computes base raised to exponent. Returns 1.0 for exponent 0 (nonzero base), 0.0 for base 0, and 0.0
 * for a negative base with a non-integer exponent. For a non-integer exponent it evaluates
 * exp(exponent * log(base)); for a positive integer exponent it multiplies base by itself that many
 * times, and for a negative integer exponent it starts from 1.0 and divides by base that many times.
 */
f64 pow_double_value(f64 base, f64 exponent)
{
  f64 accumulator;
  s32 exponentInt;

  exponentInt = (s32) exponent;
  if (base != 0.0 && exponent == 0.0) {
    return 1.0;
  }
  if (base == 0.0) {
    return 0.0;
  }
  if (base < 0.0 && exponent != exponentInt) {
    return 0.0;
  }
  if (exponent != exponentInt) {
    base = exp_double_value(exponent * log_double_value(base));
  } else if (exponent > 0.0) {
    accumulator = base;
 exponent--;
 while (exponent-- != 0.0) { base *= accumulator; }
  } else {
    accumulator = 1.0;
 while (exponent++ != 0.0) { accumulator /= base; }
    base = accumulator;
  }
  return base;
}
