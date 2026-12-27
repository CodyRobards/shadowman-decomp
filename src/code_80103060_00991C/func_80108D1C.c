#include "common.h"

f32 func_80108D1C(f32 *arg0, f32 arg1)
{
  f32 d;
  f32 v;

  d = arg0[0] * arg0[0] + arg0[1] * arg0[1] + arg0[2] * arg0[2];
  arg1 *= 1.5f;
  if (d < arg1 || d == 0.0f) {
    return 30000.0f;
  }
  v = arg1 * 30000.0f / d;
  if (v > 30000.0f) {
    v = 30000.0f;
  }
  return v;
}
